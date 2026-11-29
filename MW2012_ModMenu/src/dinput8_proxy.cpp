#include <windows.h>
#include <unknwn.h>
#include <cstdint>
#include "arabic_enabler.h"
#include "dx11_hook.h"

namespace {

HMODULE g_realDInput8 = nullptr;
HMODULE g_selfModule  = nullptr;

using FnDirectInput8Create = HRESULT(WINAPI*)(HINSTANCE, DWORD, REFIID, LPVOID*, LPUNKNOWN);
using FnDllCanUnloadNow    = HRESULT(WINAPI*)();
using FnDllGetClassObject  = HRESULT(WINAPI*)(REFCLSID, REFIID, LPVOID*);
using FnDllRegisterServer  = HRESULT(WINAPI*)();

FnDirectInput8Create g_fnDirectInput8Create = nullptr;
FnDllCanUnloadNow    g_fnDllCanUnloadNow    = nullptr;
FnDllGetClassObject  g_fnDllGetClassObject  = nullptr;
FnDllRegisterServer  g_fnDllRegisterServer  = nullptr;
FnDllRegisterServer  g_fnDllUnregisterServer = nullptr;

bool LoadRealDInput8() {
    if (g_realDInput8) return true;

    wchar_t sysDir[MAX_PATH]{};
    UINT len = GetSystemDirectoryW(sysDir, MAX_PATH);
    if (len == 0 || len >= MAX_PATH - 16) return false;

    lstrcatW(sysDir, L"\\dinput8.dll");
    g_realDInput8 = LoadLibraryW(sysDir);
    if (!g_realDInput8) return false;

    g_fnDirectInput8Create  = reinterpret_cast<FnDirectInput8Create>(GetProcAddress(g_realDInput8, "DirectInput8Create"));
    g_fnDllCanUnloadNow     = reinterpret_cast<FnDllCanUnloadNow>(GetProcAddress(g_realDInput8, "DllCanUnloadNow"));
    g_fnDllGetClassObject   = reinterpret_cast<FnDllGetClassObject>(GetProcAddress(g_realDInput8, "DllGetClassObject"));
    g_fnDllRegisterServer   = reinterpret_cast<FnDllRegisterServer>(GetProcAddress(g_realDInput8, "DllRegisterServer"));
    g_fnDllUnregisterServer = reinterpret_cast<FnDllRegisterServer>(GetProcAddress(g_realDInput8, "DllUnregisterServer"));
    return true;
}

DWORD WINAPI ModInitThread(LPVOID) {
    // Wait briefly for game window and DX11 device initialization.
    Sleep(1500);
    DX11Hook::Install();
    return 0;
}

} // namespace

extern "C" HRESULT WINAPI DirectInput8Create(HINSTANCE hinst, DWORD dwVersion, REFIID riidltf, LPVOID* ppvOut, LPUNKNOWN punkOuter) {
    if (!LoadRealDInput8() || !g_fnDirectInput8Create) return E_FAIL;
    return g_fnDirectInput8Create(hinst, dwVersion, riidltf, ppvOut, punkOuter);
}

extern "C" HRESULT WINAPI DllCanUnloadNow() {
    if (!LoadRealDInput8() || !g_fnDllCanUnloadNow) return S_FALSE;
    return g_fnDllCanUnloadNow();
}

extern "C" HRESULT WINAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) {
    if (!LoadRealDInput8() || !g_fnDllGetClassObject) return CLASS_E_CLASSNOTAVAILABLE;
    return g_fnDllGetClassObject(rclsid, riid, ppv);
}

extern "C" HRESULT WINAPI DllRegisterServer() {
    if (!LoadRealDInput8() || !g_fnDllRegisterServer) return E_FAIL;
    return g_fnDllRegisterServer();
}

extern "C" HRESULT WINAPI DllUnregisterServer() {
    if (!LoadRealDInput8() || !g_fnDllUnregisterServer) return E_FAIL;
    return g_fnDllUnregisterServer();
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_selfModule = hModule;
        DisableThreadLibraryCalls(hModule);
        LoadRealDInput8();
        ArabicEnabler::ApplyOnStartup();
        HANDLE hThread = CreateThread(nullptr, 0, ModInitThread, nullptr, 0, nullptr);
        if (hThread) CloseHandle(hThread);
    } else if (reason == DLL_PROCESS_DETACH) {
        DX11Hook::Uninstall();
        if (g_realDInput8) {
            FreeLibrary(g_realDInput8);
            g_realDInput8 = nullptr;
        }
    }
    return TRUE;
}
