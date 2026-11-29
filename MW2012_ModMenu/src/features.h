#pragma once
#include <cstdint>

struct ModState {
    // Menu
    bool menuOpen = true;

    // 1. Unlimited Nitrous
    bool unlimitedNitrous = false;

    // 3. Car Spawner
    uint32_t pendingSpawnVehicleId = 0;
    bool     useSpawnAtPos         = false;
    uint32_t customVehicleId       = 122672;
    char     vehicleSearch[64]     = {};

    // 4. Always Clean
    bool alwaysClean          = false;
    bool cleanNowRequested    = false;
    int  alwaysCleanFrameTick = 0;

    // 5. Photo Mode + Save + HUD Hide
    bool  photoModeEnabled      = false;
    bool  photoFreezeCar        = true;
    bool  photoHideHud          = true;
    bool  hideHudManual         = false;
    float photoMoveSpeed        = 20.0f;
    float photoFov              = 60.0f;
    bool  photoFovOverride      = false;
    bool  hideMenuOnCapture     = true;
    bool  savePhotoRequested    = false;
    int   capturePrepareFrames  = 0;

    // 6. Rainbow Paint Mode
    bool     rainbowMode        = false;
    float    rainbowSpeed       = 6.0f;
    float    rainbowAccum       = 0.0f;
    uint32_t rainbowIndex       = 0;
    uint32_t rainbowFoundCount  = 0;
    uint32_t lastAppliedColour  = 0;
    bool     stepPaintOnce      = false;

    // 7. FPS Camera Mode (Cockpit / Hood)
    bool  fpsCamEnabled     = false;
    float fpsForwardOff     = 0.25f;
    float fpsUpOff          = 1.05f;
    float fpsRightOff       = -0.35f;

    // 8. Custom FPS Limit / Unlock (via MW2012_ModMenu.ini)
    bool unlockFps = false;
    int  targetFps = 60; // 0 = uncapped, 60 = default, 70 = 70Hz, 120, 144, etc.

    // 8. No Police, No Traffic, No Crash Cam, Time of Day, Language
    bool  noPoliceEnabled  = false;
    bool  clearCopsNow     = false;
    int   noPoliceTick     = 0;
    bool  noTrafficEnabled = false;
    bool  noCrashCam       = false;
    float timeOfDayHours   = 12.0f;
    bool  lockTimeOfDay    = false;
    bool  applyTimeNow     = false;
    int   timeTick         = 0;
    bool  enableArabic     = false;

    // Diagnostics / Crash Guard
    bool     fpsHookInstalled   = false;
    uint32_t caughtExceptions   = 0;
    uint32_t lastExceptionCode  = 0;
    char     lastStatusMsg[160] = "Ready.";
};

namespace Features {
    ModState& State();
    void InstallHooks();
    void LoadIni();
    void SaveIni();
    void HandleHotkeys();
    void Shutdown();
    void SetStatus(const char* fmt, ...);
}
