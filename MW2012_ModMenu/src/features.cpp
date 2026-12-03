#include "features.h"
#include "detour.h"
#include "game_offsets.h"
#include <windows.h>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <vector>

namespace {

ModState g_state{};

Detour32 g_fpsHook;

using FnFrameTimerStep = int(__thiscall*)(uint8_t*, uint32_t, uint32_t, uint32_t);
FnFrameTimerStep g_origFrameTimerStep = nullptr;

bool g_wasNitrous      = false;
bool g_wasPhotoMode    = false;
bool g_wasFpsCam       = false;
bool g_wasPhotoFrozen  = false;
bool g_wasNoTraffic    = false;
bool g_wasNoCrashCam   = false;
bool g_hudHiddenByMod  = false;
bool g_prevKeyDown[256]{};

GameOffsets::Vec4 g_photoPos{ 0, 0, 0, 1 };
float g_photoYaw   = 0.0f;
float g_photoPitch = 0.0f;

std::vector<uint32_t> g_paintIds;
LARGE_INTEGER g_gameFreq{};
LARGE_INTEGER g_gameLastTick{};

constexpr const char* kIniPath = ".\\MW2012_ModMenu.ini";

bool IsKeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

bool IsKeyEdgePressed(int vk) {
    bool down = IsKeyDown(vk);
    bool edge = down && !g_prevKeyDown[vk & 0xFF];
    g_prevKeyDown[vk & 0xFF] = down;
    return edge;
}

void Normalize3(float& x, float& y, float& z) {
    float len = std::sqrt(x * x + y * y + z * z);
    if (len > 1e-5f) {
        x /= len;
        y /= len;
        z /= len;
    }
}

bool SafeInvokeRaw(void (*fn)(void*), void* ctx, uint32_t* outCode) {
    __try {
        fn(ctx);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        if (outCode) *outCode = GetExceptionCode();
        return false;
    }
}

template <typename Fn>
bool SafeRun(const char* featureName, bool* disableToggleOnFault, Fn&& fn) {
    struct Wrapper {
        Fn* ptr;
        static void Call(void* p) { (*static_cast<Wrapper*>(p)->ptr)(); }
    } w{ &fn };

    uint32_t code = 0;
    if (!SafeInvokeRaw(&Wrapper::Call, &w, &code)) {
        if (disableToggleOnFault) *disableToggleOnFault = false;
        g_state.caughtExceptions++;
        g_state.lastExceptionCode = code;
        Features::SetStatus("Crash prevented in %s (0x%08X) - disabled", featureName, code);
        return false;
    }
    return true;
}

void UpdateNitrous() {
    auto& st = g_state;
    if (st.unlimitedNitrous) {
        GameOffsets::SetInfiniteNitrous(true);
        g_wasNitrous = true;
    } else if (g_wasNitrous) {
        GameOffsets::SetInfiniteNitrous(false);
        g_wasNitrous = false;
    }
}

void UpdateAlwaysClean() {
    auto& st = g_state;
    if (st.cleanNowRequested) {
        GameOffsets::CleanAndRepairLocalVehicle();
        st.cleanNowRequested = false;
        Features::SetStatus("Vehicle cleaned & repaired.");
    }
    if (st.alwaysClean) {
        if ((st.alwaysCleanFrameTick++ % 30) == 0) {
            GameOffsets::CleanAndRepairLocalVehicle();
        }
    }
}

void UpdateCarSpawner() {
    auto& st = g_state;
    if (st.pendingSpawnVehicleId != 0) {
        uint32_t id = st.pendingSpawnVehicleId;
        st.pendingSpawnVehicleId = 0;
        if (st.useSpawnAtPos) {
            GameOffsets::SpawnLocalPlayerVehicle(id);
        } else {
            GameOffsets::ChangeLocalPlayerVehicle(id);
        }
        Features::SetStatus("Requested vehicle ID %u.", id);
    }
}

void UpdateRainbowMode(float dt) {
    auto& st = g_state;
    if (!st.rainbowMode && !st.stepPaintOnce) return;

    if (g_paintIds.empty()) {
        GameOffsets::CollectAllPaintColourIds(g_paintIds);
        st.rainbowFoundCount = static_cast<uint32_t>(g_paintIds.size());
    }
    if (g_paintIds.empty()) {
        st.stepPaintOnce = false;
        return;
    }

    uint32_t count = static_cast<uint32_t>(g_paintIds.size());
    if (st.stepPaintOnce) {
        st.stepPaintOnce = false;
        st.rainbowIndex = (st.rainbowIndex + 1u) % count;
        st.lastAppliedColour = g_paintIds[st.rainbowIndex];
        GameOffsets::ApplyPaintByColourId(st.lastAppliedColour);
        Features::SetStatus("Applied Paint ID 0x%08X (%u/%u)", st.lastAppliedColour, st.rainbowIndex + 1u, count);
    }

    if (!st.rainbowMode) return;
    st.rainbowAccum += st.rainbowSpeed * dt;
    if (st.rainbowAccum >= 1.0f) {
        uint32_t steps = static_cast<uint32_t>(st.rainbowAccum);
        st.rainbowAccum -= static_cast<float>(steps);
        st.rainbowIndex = (st.rainbowIndex + steps) % count;
        st.lastAppliedColour = g_paintIds[st.rainbowIndex];
        GameOffsets::ApplyPaintByColourId(st.lastAppliedColour);
    }
}

void UpdateNoPolice() {
    auto& st = g_state;
    if (st.clearCopsNow) {
        st.clearCopsNow = false;
        GameOffsets::RemoveAllCopsAndResetHeat();
        Features::SetStatus("Cleared heat and removed active cops.");
    }
    if (st.noPoliceEnabled) {
        if ((st.noPoliceTick++ % 45) == 0) {
            GameOffsets::RemoveAllCopsAndResetHeat();
        } else {
            uintptr_t slotPtr = reinterpret_cast<uintptr_t>(GameOffsets::GetLocalPlayerVehicleSlot());
            if (slotPtr && GameOffsets::IsReadable(reinterpret_cast<void*>(slotPtr + 0x3D8), 20)) {
                *reinterpret_cast<float*>(slotPtr + 0x3D8) = 0.0f;
                *reinterpret_cast<float*>(slotPtr + 0x3DC) = 0.0f;
                *reinterpret_cast<float*>(slotPtr + 0x3E8) = 0.0f;
            }
        }
    }
}

void UpdateNoTraffic() {
    auto& st = g_state;
    if (st.noTrafficEnabled && !g_wasNoTraffic) {
        GameOffsets::SetTrafficEnabled(false);
        g_wasNoTraffic = true;
        Features::SetStatus("Traffic disabled.");
    } else if (!st.noTrafficEnabled && g_wasNoTraffic) {
        GameOffsets::SetTrafficEnabled(true);
        g_wasNoTraffic = false;
        Features::SetStatus("Traffic restored.");
    }
}

void UpdateNoCrashCam() {
    auto& st = g_state;
    if (st.noCrashCam) {
        GameOffsets::SetLocalPlayerInvulnerable(true);
        g_wasNoCrashCam = true;
    } else if (g_wasNoCrashCam) {
        GameOffsets::SetLocalPlayerInvulnerable(false);
        g_wasNoCrashCam = false;
    }
}

void UpdateTimeOfDay() {
    auto& st = g_state;
    if (st.applyTimeNow) {
        st.applyTimeNow = false;
        if (GameOffsets::SetTimeOfDayHours(st.timeOfDayHours)) {
            int hh = static_cast<int>(st.timeOfDayHours) % 24;
            int mm = static_cast<int>((st.timeOfDayHours - std::floor(st.timeOfDayHours)) * 60.0f);
            Features::SetStatus("Time of Day set to %02d:%02d.", hh, mm);
        } else {
            Features::SetStatus("Time of Day unavailable right now.");
        }
    }
    if (st.lockTimeOfDay) {
        GameOffsets::LockTimeOfDayDirect(st.timeOfDayHours);
    }
}

void UpdatePhotoAndFpsCamera(float dt) {
    auto& st = g_state;

    // HUD hide handling
    bool shouldHideHud = st.hideHudManual
        || (st.photoModeEnabled && st.photoHideHud)
        || (st.capturePrepareFrames > 0);
    if (int* hideCounter = GameOffsets::GetHideHudRequestCounter()) {
        if (shouldHideHud && !g_hudHiddenByMod) {
            (*hideCounter)++;
            g_hudHiddenByMod = true;
        } else if (!shouldHideHud && g_hudHiddenByMod) {
            if (*hideCounter > 0) (*hideCounter)--;
            g_hudHiddenByMod = false;
        }
    }

    // Car freeze for Photo Mode
    bool shouldFreeze = st.photoModeEnabled && st.photoFreezeCar;
    if (shouldFreeze) {
        GameOffsets::SetCarFrozen(true);
        g_wasPhotoFrozen = true;
    } else if (g_wasPhotoFrozen) {
        GameOffsets::SetCarFrozen(false);
        g_wasPhotoFrozen = false;
    }

    // Photo Mode (TransitionCameraToLocation once, then SetCameraTransitionLocation)
    if (st.photoModeEnabled && !g_wasPhotoMode) {
        st.fpsCamEnabled = false;
        if (g_wasFpsCam) {
            g_wasFpsCam = false;
        }
        GameOffsets::Vec4 pos{}, dir{};
        if (GameOffsets::GetCameraState(pos, dir)) {
            g_photoPos = pos;
            Normalize3(dir.x, dir.y, dir.z);
            g_photoPitch = std::asin(dir.y < -0.99f ? -0.99f : (dir.y > 0.99f ? 0.99f : dir.y));
            g_photoYaw   = std::atan2(dir.x, dir.z);
        }
        GameOffsets::TransitionCameraToLocation(g_photoPos, dir, 0.0f);
        g_wasPhotoMode = true;
    } else if (!st.photoModeEnabled && g_wasPhotoMode) {
        GameOffsets::TransitionCameraToGameplay();
        if (st.photoFovOverride) {
            GameOffsets::SetCameraFov(60.0f);
        }
        g_wasPhotoMode = false;
    }

    if (st.photoModeEnabled) {
        if (!st.menuOpen) {
            float lookSpeed = 1.8f * dt;
            if (IsKeyDown(VK_LEFT))  g_photoYaw   -= lookSpeed;
            if (IsKeyDown(VK_RIGHT)) g_photoYaw   += lookSpeed;
            if (IsKeyDown(VK_UP))    g_photoPitch += lookSpeed;
            if (IsKeyDown(VK_DOWN))  g_photoPitch -= lookSpeed;
            if (g_photoPitch > 1.50f)  g_photoPitch = 1.50f;
            if (g_photoPitch < -1.50f) g_photoPitch = -1.50f;
        }

        float cosP = std::cos(g_photoPitch);
        float fx = std::sin(g_photoYaw) * cosP;
        float fy = std::sin(g_photoPitch);
        float fz = std::cos(g_photoYaw) * cosP;

        float rx = fz;
        float rz = -fx;
        float rlen = std::sqrt(rx * rx + rz * rz);
        if (rlen > 1e-5f) { rx /= rlen; rz /= rlen; }

        float mx = 0.0f, my = 0.0f, mz = 0.0f;
        if (!st.menuOpen) {
            if (IsKeyDown('W')) { mx += fx; my += fy; mz += fz; }
            if (IsKeyDown('S')) { mx -= fx; my -= fy; mz -= fz; }
            if (IsKeyDown('D')) { mx += rx; mz += rz; }
            if (IsKeyDown('A')) { mx -= rx; mz -= rz; }
            if (IsKeyDown('E') || IsKeyDown(VK_SPACE))   { my += 1.0f; }
            if (IsKeyDown('Q') || IsKeyDown(VK_CONTROL)) { my -= 1.0f; }
        }

        float speed = st.photoMoveSpeed * (IsKeyDown(VK_SHIFT) ? 3.0f : 1.0f);
        Normalize3(mx, my, mz);
        g_photoPos.x += mx * speed * dt;
        g_photoPos.y += my * speed * dt;
        g_photoPos.z += mz * speed * dt;
        g_photoPos.w = 1.0f;

        GameOffsets::Vec4 dir{ fx, fy, fz, 0.0f };
        GameOffsets::SetCameraTransitionLocation(g_photoPos, dir);
        GameOffsets::SetCameraFov(st.photoFov);
        return;
    }

    // FPS Camera Mode
    if (st.fpsCamEnabled && !g_wasFpsCam) {
        GameOffsets::Vec4 right{}, up{}, fwd{}, pos{};
        if (GameOffsets::GetPlayerVehicleMatrix(right, up, fwd, pos)) {
            GameOffsets::Vec4 camPos{
                pos.x + right.x * st.fpsRightOff + up.x * st.fpsUpOff + fwd.x * st.fpsForwardOff,
                pos.y + right.y * st.fpsRightOff + up.y * st.fpsUpOff + fwd.y * st.fpsForwardOff,
                pos.z + right.z * st.fpsRightOff + up.z * st.fpsUpOff + fwd.z * st.fpsForwardOff,
                1.0f
            };
            GameOffsets::TransitionCameraToLocation(camPos, fwd, 0.0f);
        }
        g_wasFpsCam = true;
    } else if (!st.fpsCamEnabled && g_wasFpsCam) {
        GameOffsets::TransitionCameraToGameplay();
        g_wasFpsCam = false;
    }

    if (st.fpsCamEnabled) {
        GameOffsets::Vec4 right{}, up{}, fwd{}, pos{};
        if (GameOffsets::GetPlayerVehicleMatrix(right, up, fwd, pos)) {
            GameOffsets::Vec4 camPos{
                pos.x + right.x * st.fpsRightOff + up.x * st.fpsUpOff + fwd.x * st.fpsForwardOff,
                pos.y + right.y * st.fpsRightOff + up.y * st.fpsUpOff + fwd.y * st.fpsForwardOff,
                pos.z + right.z * st.fpsRightOff + up.z * st.fpsUpOff + fwd.z * st.fpsForwardOff,
                1.0f
            };
            GameOffsets::Vec4 lookDir{ -fwd.x, -fwd.y, -fwd.z, 0.0f };
            GameOffsets::SetCameraTransitionLocation(camPos, lookDir);
        }
    }

    if (st.photoFovOverride) {
        GameOffsets::SetCameraFov(st.photoFov);
    }
}

// Frame timer layout (reverse engineered from NFS13.exe, timer object = world + 0x623AC0):
//   +0x20  : tick period (100 ns units) the engine's limiter waits for (166666 = 60 Hz)
//   +0x36  : "uncapped" flag
// The timer call returns how many fixed simulation steps to run this frame. Its caller passes
// min=1 / max=8 steps, so at any frame rate above 60 the engine is forced to run at least one
// 1/60 s step per rendered frame and the whole game (physics, traffic AI, audio, camera) runs
// faster than real time. Changing the step length is NOT safe: only some systems read it, the rest
// assume a fixed 1/60 s tick, which is what made traffic fly and audio pitch wobble.
// Instead we leave the step length untouched and decide the step COUNT ourselves with an
// accumulator, so the simulation always advances in native 1/60 s steps at real-time speed.
constexpr float kNativeTickSec = 166666.0f / 10000000.0f;
constexpr int   kMaxCatchUpSteps = 4;

int __fastcall HookedFrameTimerStep(uint8_t* frameTimer, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    const bool timerOk = frameTimer && GameOffsets::IsReadable(frameTimer + 0x20, 0x18);

    // Configure the engine's own limiter (it waits inside the original call).
    if (timerOk) {
        if (g_state.unlockFps) {
            if (g_state.targetFps <= 0) {
                frameTimer[0x36] = 1; // Completely uncapped
            } else {
                frameTimer[0x36] = 0;
                uint64_t ticks = 10000000ULL / static_cast<uint64_t>(g_state.targetFps);
                *reinterpret_cast<uint64_t*>(frameTimer + 0x20) = ticks;
            }
        } else {
            frameTimer[0x36] = 0;
            *reinterpret_cast<uint64_t*>(frameTimer + 0x20) = 166666ULL; // 60 Hz default
        }
    }

    int steps = g_origFrameTimerStep(frameTimer, a1, a2, a3);

    // Wall-clock duration of the whole frame (previous return to this return).
    if (g_gameFreq.QuadPart == 0) {
        QueryPerformanceFrequency(&g_gameFreq);
        QueryPerformanceCounter(&g_gameLastTick);
    }
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    float dt = static_cast<float>(now.QuadPart - g_gameLastTick.QuadPart) / static_cast<float>(g_gameFreq.QuadPart);
    g_gameLastTick = now;
    if (dt <= 0.0f || dt > 0.25f) dt = 1.0f / 60.0f;

    if (timerOk) {
        static double s_accum = 0.0;
        static bool   s_wasUnlocked = false;

        if (g_state.unlockFps) {
            if (!s_wasUnlocked) { s_wasUnlocked = true; s_accum = 0.0; }
            s_accum += static_cast<double>(dt);
            int n = static_cast<int>(s_accum / kNativeTickSec);
            if (n > kMaxCatchUpSteps) { n = kMaxCatchUpSteps; s_accum = 0.0; }
            else                      { s_accum -= static_cast<double>(n) * kNativeTickSec; }
            steps = n;
            // Second timer output (unclamped step count) feeds the game clock; keep it consistent.
            int* outSteps = reinterpret_cast<int*>(a3);
            if (outSteps && GameOffsets::IsReadable(outSteps, 4)) *outSteps = n;
        } else {
            s_wasUnlocked = false;
        }
    }
    SafeRun("CarSpawner",  nullptr,                   []() { UpdateCarSpawner(); });
    SafeRun("Nitrous",     &g_state.unlimitedNitrous, []() { UpdateNitrous(); });
    SafeRun("AlwaysClean", &g_state.alwaysClean,      []() { UpdateAlwaysClean(); });
    SafeRun("RainbowPaint",&g_state.rainbowMode,      [dt]() { UpdateRainbowMode(dt); });
    SafeRun("NoPolice",    &g_state.noPoliceEnabled,  []() { UpdateNoPolice(); });
    SafeRun("NoTraffic",   &g_state.noTrafficEnabled, []() { UpdateNoTraffic(); });
    SafeRun("NoCrashCam",  &g_state.noCrashCam,       []() { UpdateNoCrashCam(); });
    SafeRun("TimeOfDay",   &g_state.lockTimeOfDay,    []() { UpdateTimeOfDay(); });
    SafeRun("Camera",      &g_state.photoModeEnabled, [dt]() { UpdatePhotoAndFpsCamera(dt); });

    return steps;
}

} // namespace

namespace Features {

ModState& State() {
    return g_state;
}

void SetStatus(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(g_state.lastStatusMsg, sizeof(g_state.lastStatusMsg), fmt, args);
    va_end(args);
}

void LoadIni() {
    DWORD attr = GetFileAttributesA(kIniPath);
    if (attr == INVALID_FILE_ATTRIBUTES) {
        SaveIni();
        return;
    }
    g_state.unlockFps = GetPrivateProfileIntA("FPS", "UnlockFPS", 0, kIniPath) != 0;
    int tgt = static_cast<int>(GetPrivateProfileIntA("FPS", "TargetFPS", 60, kIniPath));
    if (tgt < 0) tgt = 0;
    if (tgt > 300) tgt = 300;
    g_state.targetFps = tgt;
    g_state.enableArabic = GetPrivateProfileIntA("Language", "EnableArabic", 0, kIniPath) != 0;
    SetStatus("Loaded MW2012_ModMenu.ini (Unlock=%d, TargetFPS=%d, Arabic=%d)",
        g_state.unlockFps ? 1 : 0, g_state.targetFps, g_state.enableArabic ? 1 : 0);
}

void SaveIni() {
    char buf[32]{};
    std::snprintf(buf, sizeof(buf), "%d", g_state.unlockFps ? 1 : 0);
    WritePrivateProfileStringA("FPS", "UnlockFPS", buf, kIniPath);
    std::snprintf(buf, sizeof(buf), "%d", g_state.targetFps);
    WritePrivateProfileStringA("FPS", "TargetFPS", buf, kIniPath);
    std::snprintf(buf, sizeof(buf), "%d", g_state.enableArabic ? 1 : 0);
    WritePrivateProfileStringA("Language", "EnableArabic", buf, kIniPath);
    SetStatus("Saved MW2012_ModMenu.ini (TargetFPS=%d, Arabic=%d)", g_state.targetFps, g_state.enableArabic ? 1 : 0);
}

void InstallHooks() {
    for (int vk = 0; vk < 256; ++vk) {
        g_prevKeyDown[vk] = IsKeyDown(vk);
    }

    LoadIni();

    g_state.fpsHookInstalled = g_fpsHook.Hook(
        GameOffsets::Ptr<void*>(GameOffsets::RVA_FN_FRAME_TIMER_STEP),
        reinterpret_cast<void*>(&HookedFrameTimerStep),
        10,
        reinterpret_cast<void**>(&g_origFrameTimerStep)
    );
}

void HandleHotkeys() {
    if (IsKeyEdgePressed(VK_INSERT) || IsKeyEdgePressed(VK_F1)) g_state.menuOpen         = !g_state.menuOpen;
    if (IsKeyEdgePressed(VK_F3))                                g_state.unlimitedNitrous = !g_state.unlimitedNitrous;
    if (IsKeyEdgePressed(VK_F4))                                g_state.alwaysClean      = !g_state.alwaysClean;
    if (IsKeyEdgePressed(VK_F5)) {
        g_state.photoModeEnabled = !g_state.photoModeEnabled;
        if (g_state.photoModeEnabled) g_state.fpsCamEnabled = false;
    }
    if (IsKeyEdgePressed(VK_F6))                                g_state.rainbowMode      = !g_state.rainbowMode;
    if (IsKeyEdgePressed(VK_F7)) {
        g_state.fpsCamEnabled = !g_state.fpsCamEnabled;
        if (g_state.fpsCamEnabled) g_state.photoModeEnabled = false;
    }
    if (IsKeyEdgePressed(VK_F8))                                g_state.unlockFps        = !g_state.unlockFps;
    if (IsKeyEdgePressed(VK_F9)) {
        g_state.savePhotoRequested   = true;
        g_state.capturePrepareFrames = 3;
    }
    if (IsKeyEdgePressed(VK_F10))                               g_state.noPoliceEnabled  = !g_state.noPoliceEnabled;
    if (IsKeyEdgePressed(VK_F11))                               g_state.noTrafficEnabled = !g_state.noTrafficEnabled;
    if (IsKeyEdgePressed(VK_F12))                               g_state.noCrashCam       = !g_state.noCrashCam;
}

void Shutdown() {
    SafeRun("Shutdown", nullptr, []() {
        if (g_wasNitrous) GameOffsets::SetInfiniteNitrous(false);
        if (g_wasNoTraffic) GameOffsets::SetTrafficEnabled(true);
        if (g_wasNoCrashCam) GameOffsets::SetLocalPlayerInvulnerable(false);
        if (g_wasPhotoFrozen) GameOffsets::SetCarFrozen(false);
        if (g_wasPhotoMode || g_wasFpsCam) GameOffsets::TransitionCameraToGameplay();
        if (g_hudHiddenByMod) {
            if (int* c = GameOffsets::GetHideHudRequestCounter()) {
                if (*c > 0) (*c)--;
            }
            g_hudHiddenByMod = false;
        }
    });
    g_fpsHook.Unhook();
}

} // namespace Features
