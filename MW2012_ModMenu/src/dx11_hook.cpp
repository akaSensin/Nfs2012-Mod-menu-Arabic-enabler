#include "dx11_hook.h"
#include "detour.h"
#include "features.h"
#include "menu.h"

#include <d3d11.h>
#include <dxgi.h>
#include <windows.h>
#include <wincodec.h>
#include <cstdio>
#include <vector>

#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace {

using FnPresent       = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain*, UINT, UINT);
using FnResizeBuffers = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);

VTableHook g_presentHook;
VTableHook g_resizeHook;

FnPresent       g_origPresent       = nullptr;
FnResizeBuffers g_origResizeBuffers = nullptr;

ID3D11Device*           g_device  = nullptr;
ID3D11DeviceContext*    g_context = nullptr;
ID3D11RenderTargetView* g_rtv     = nullptr;
HWND                    g_hwnd    = nullptr;
WNDPROC                 g_origWndProc = nullptr;
bool                    g_imguiInit   = false;
bool                    g_modDisabled = false;

void CreateRenderTarget(IDXGISwapChain* swapChain) {
    if (g_rtv || !g_device || !swapChain) return;
    ID3D11Texture2D* backBuffer = nullptr;
    if (SUCCEEDED(swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer))) && backBuffer) {
        g_device->CreateRenderTargetView(backBuffer, nullptr, &g_rtv);
        backBuffer->Release();
    }
}

void ReleaseRenderTarget() {
    if (g_rtv) {
        g_rtv->Release();
        g_rtv = nullptr;
    }
}

bool SaveBackbufferToPng(IDXGISwapChain* swapChain) {
    if (!swapChain || !g_device || !g_context) return false;

    ID3D11Texture2D* backBuffer = nullptr;
    if (FAILED(swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer))) || !backBuffer) return false;

    D3D11_TEXTURE2D_DESC desc{};
    backBuffer->GetDesc(&desc);
    desc.BindFlags      = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.Usage          = D3D11_USAGE_STAGING;
    desc.MiscFlags      = 0;
    desc.SampleDesc.Count   = 1;
    desc.SampleDesc.Quality = 0;

    ID3D11Texture2D* staging = nullptr;
    if (FAILED(g_device->CreateTexture2D(&desc, nullptr, &staging)) || !staging) {
        backBuffer->Release();
        return false;
    }

    g_context->CopyResource(staging, backBuffer);
    backBuffer->Release();

    D3D11_MAPPED_SUBRESOURCE mapped{};
    if (FAILED(g_context->Map(staging, 0, D3D11_MAP_READ, 0, &mapped))) {
        staging->Release();
        return false;
    }

    const uint32_t w = desc.Width;
    const uint32_t h = desc.Height;
    const uint32_t stride = w * 3;
    std::vector<uint8_t> pixels(static_cast<size_t>(stride) * h, 0);
    const bool isBgra = (desc.Format == DXGI_FORMAT_B8G8R8A8_UNORM || desc.Format == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB);

    for (uint32_t y = 0; y < h; ++y) {
        const uint8_t* src = static_cast<const uint8_t*>(mapped.pData) + static_cast<size_t>(y) * mapped.RowPitch;
        uint8_t* dst = pixels.data() + static_cast<size_t>(y) * stride;
        for (uint32_t x = 0; x < w; ++x) {
            const uint8_t c0 = src[x * 4 + 0];
            const uint8_t c1 = src[x * 4 + 1];
            const uint8_t c2 = src[x * 4 + 2];
            if (isBgra) {
                dst[x * 3 + 0] = c0;
                dst[x * 3 + 1] = c1;
                dst[x * 3 + 2] = c2;
            } else {
                dst[x * 3 + 0] = c2;
                dst[x * 3 + 1] = c1;
                dst[x * 3 + 2] = c0;
            }
        }
    }

    g_context->Unmap(staging, 0);
    staging->Release();

    CreateDirectoryA("MW2012_Screenshots", nullptr);
    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t wpath[MAX_PATH]{};
    std::swprintf(
        wpath, MAX_PATH,
        L"MW2012_Screenshots\\photo_%04u%02u%02u_%02u%02u%02u.png",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond
    );

    HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    bool shouldUninit = (comHr == S_OK || comHr == S_FALSE);

    bool ok = false;
    IWICImagingFactory* factory = nullptr;
    IWICStream* stream = nullptr;
    IWICBitmapEncoder* encoder = nullptr;
    IWICBitmapFrameEncode* frame = nullptr;

    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) && factory) {
        if (SUCCEEDED(factory->CreateStream(&stream)) && stream &&
            SUCCEEDED(stream->InitializeFromFilename(wpath, GENERIC_WRITE)) &&
            SUCCEEDED(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder)) && encoder &&
            SUCCEEDED(encoder->Initialize(stream, WICBitmapEncoderNoCache)) &&
            SUCCEEDED(encoder->CreateNewFrame(&frame, nullptr)) && frame &&
            SUCCEEDED(frame->Initialize(nullptr)) &&
            SUCCEEDED(frame->SetSize(w, h))) {
            WICPixelFormatGUID fmt = GUID_WICPixelFormat24bppBGR;
            if (SUCCEEDED(frame->SetPixelFormat(&fmt)) &&
                SUCCEEDED(frame->WritePixels(h, stride, static_cast<UINT>(pixels.size()), pixels.data())) &&
                SUCCEEDED(frame->Commit()) &&
                SUCCEEDED(encoder->Commit())) {
                ok = true;
            }
        }
    }

    if (frame)   frame->Release();
    if (encoder) encoder->Release();
    if (stream)  stream->Release();
    if (factory) factory->Release();
    if (shouldUninit) CoUninitialize();

    if (ok) {
        Features::SetStatus(
            "Saved MW2012_Screenshots\\photo_%04u%02u%02u_%02u%02u%02u.png",
            st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond
        );
        return true;
    }

    Features::SetStatus("Failed to write PNG screenshot file.");
    return false;
}

LRESULT CALLBACK HookedWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_imguiInit && !g_modDisabled && Features::State().menuOpen) {
        if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam)) {
            return TRUE;
        }
        if (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) return TRUE;
        if (msg >= WM_KEYFIRST && msg <= WM_KEYLAST) {
            if (wParam != VK_INSERT && wParam != VK_F1) return TRUE;
        }
    }
    return CallWindowProcW(g_origWndProc, hWnd, msg, wParam, lParam);
}

bool InitImGui(IDXGISwapChain* swapChain) {
    if (FAILED(swapChain->GetDevice(IID_PPV_ARGS(&g_device))) || !g_device) {
        return false;
    }
    g_device->GetImmediateContext(&g_context);

    DXGI_SWAP_CHAIN_DESC desc{};
    swapChain->GetDesc(&desc);
    g_hwnd = desc.OutputWindow;

    CreateRenderTarget(swapChain);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;

    Menu::ApplyTheme();

    ImGui_ImplWin32_Init(g_hwnd);
    ImGui_ImplDX11_Init(g_device, g_context);

    g_origWndProc = reinterpret_cast<WNDPROC>(
        SetWindowLongPtrW(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(HookedWndProc))
    );

    Features::InstallHooks();
    g_imguiInit = true;
    return true;
}

void RunFrameSafe(IDXGISwapChain* swapChain) {
    if (!g_imguiInit) {
        InitImGui(swapChain);
    }
    if (!g_imguiInit) return;

    Features::HandleHotkeys();

    auto& st = Features::State();

    // Wait a couple frames after capture request so game HUD finishes hiding before readback.
    if (st.savePhotoRequested) {
        if (st.capturePrepareFrames > 0) {
            st.capturePrepareFrames--;
            if (st.hideMenuOnCapture) {
                return;
            }
        } else {
            st.savePhotoRequested = false;
            if (st.hideMenuOnCapture) {
                SaveBackbufferToPng(swapChain);
                return;
            }
        }
    }

    if (!g_rtv) {
        CreateRenderTarget(swapChain);
    }

    ImGui::GetIO().MouseDrawCursor = st.menuOpen;

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    Menu::Render();

    ImGui::Render();
    if (g_rtv) {
        g_context->OMSetRenderTargets(1, &g_rtv, nullptr);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }

    if (st.savePhotoRequested && !st.hideMenuOnCapture && st.capturePrepareFrames <= 0) {
        st.savePhotoRequested = false;
        SaveBackbufferToPng(swapChain);
    }
}

void RunFrameGuarded(IDXGISwapChain* swapChain) {
    __try {
        RunFrameSafe(swapChain);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        Features::State().caughtExceptions++;
        Features::State().lastExceptionCode = GetExceptionCode();
        Features::SetStatus("Overlay exception caught (0x%08X)", Features::State().lastExceptionCode);
    }
}

HRESULT STDMETHODCALLTYPE HookedPresent(IDXGISwapChain* swapChain, UINT syncInterval, UINT flags) {
    if (!g_modDisabled) {
        RunFrameGuarded(swapChain);
    }

    if (Features::State().unlockFps) {
        syncInterval = 0;
    }
    return g_origPresent(swapChain, syncInterval, flags);
}

HRESULT STDMETHODCALLTYPE HookedResizeBuffers(
    IDXGISwapChain* swapChain,
    UINT bufferCount,
    UINT width,
    UINT height,
    DXGI_FORMAT newFormat,
    UINT swapChainFlags
) {
    ReleaseRenderTarget();
    HRESULT hr = g_origResizeBuffers(swapChain, bufferCount, width, height, newFormat, swapChainFlags);
    if (SUCCEEDED(hr) && g_imguiInit) {
        CreateRenderTarget(swapChain);
    }
    return hr;
}

bool GetSwapChainVTable(void**& outVTable) {
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = DefWindowProcW;
    wc.hInstance     = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"MW2012DummyDX11Wnd";
    RegisterClassExW(&wc);

    HWND dummyHwnd = CreateWindowExW(
        0, wc.lpszClassName, L"", WS_OVERLAPPEDWINDOW,
        0, 0, 100, 100, nullptr, nullptr, wc.hInstance, nullptr
    );
    if (!dummyHwnd) {
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return false;
    }

    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferCount       = 1;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage       = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow      = dummyHwnd;
    sd.SampleDesc.Count  = 1;
    sd.Windowed          = TRUE;
    sd.SwapEffect        = DXGI_SWAP_EFFECT_DISCARD;

    IDXGISwapChain*      dummySwap = nullptr;
    ID3D11Device*        dummyDev  = nullptr;
    ID3D11DeviceContext* dummyCtx  = nullptr;
    D3D_FEATURE_LEVEL    fl        = D3D_FEATURE_LEVEL_11_0;

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        &fl, 1, D3D11_SDK_VERSION,
        &sd, &dummySwap, &dummyDev, nullptr, &dummyCtx
    );

    bool ok = false;
    if (SUCCEEDED(hr) && dummySwap) {
        outVTable = *reinterpret_cast<void***>(dummySwap);
        ok = true;
    }

    if (dummyCtx)  dummyCtx->Release();
    if (dummyDev)  dummyDev->Release();
    if (dummySwap) dummySwap->Release();
    DestroyWindow(dummyHwnd);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return ok;
}

} // namespace

namespace DX11Hook {

bool Install() {
    void** vtable = nullptr;
    if (!GetSwapChainVTable(vtable)) return false;

    bool ok1 = g_presentHook.Hook(vtable, 8,  reinterpret_cast<void*>(HookedPresent),       reinterpret_cast<void**>(&g_origPresent));
    bool ok2 = g_resizeHook.Hook(vtable,  13, reinterpret_cast<void*>(HookedResizeBuffers), reinterpret_cast<void**>(&g_origResizeBuffers));
    return ok1 && ok2;
}

void Uninstall() {
    g_modDisabled = true;
    Features::Shutdown();

    g_presentHook.Unhook();
    g_resizeHook.Unhook();

    if (g_hwnd && g_origWndProc) {
        SetWindowLongPtrW(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_origWndProc));
        g_origWndProc = nullptr;
    }

    if (g_imguiInit) {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        g_imguiInit = false;
    }

    ReleaseRenderTarget();
    if (g_context) { g_context->Release(); g_context = nullptr; }
    if (g_device)  { g_device->Release();  g_device  = nullptr; }
}

} // namespace DX11Hook
