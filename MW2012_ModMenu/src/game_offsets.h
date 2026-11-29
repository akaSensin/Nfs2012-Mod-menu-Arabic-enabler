#pragma once
#include <windows.h>
#include <cstdint>
#include <vector>

/// Verified RVAs for Need for Speed: Most Wanted (2012) - NFS13.exe v1.4.0.0
/// ImageBase = 0x00400000
namespace GameOffsets {

inline uintptr_t Base() {
    static uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
    return base;
}

template <typename T>
inline T Ptr(uintptr_t rva) {
    return reinterpret_cast<T>(Base() + rva);
}

// --- Global Singletons (RVA from ImageBase 0x400000) ---
constexpr uintptr_t RVA_GAME_WORLD   = 0x00D77870; // 0x01177870
constexpr uintptr_t RVA_GAME_WORLD_2 = 0x00D77868; // 0x01177868
constexpr uintptr_t RVA_VEHICLE_MGR  = 0x00CEDAE4; // 0x010EDAE4
constexpr uintptr_t RVA_CAMERA_SYS   = 0x00CEDAF4; // 0x010EDAF4
constexpr uintptr_t RVA_ENV_SYS      = 0x00CEDAFC; // 0x010EDAFC
constexpr uintptr_t RVA_VEHICLE_CMDQ = 0x00CEDB2C; // 0x010EDB2C
constexpr uintptr_t RVA_ENV_CMDQ     = 0x00CEDB38; // 0x010EDB38

// --- Struct Offsets ---
constexpr uintptr_t OFF_WORLD_TRAFFIC_MGR      = 0x2EF64;
constexpr uintptr_t OFF_WORLD_ENV_MGR          = 0x2F0A0;
constexpr uintptr_t OFF_WORLD_VEHICLE_SLOT_MGR = 0x2F3DC;
constexpr uintptr_t OFF_WORLD_ROLLOUT_MGR      = 0x2F404;
constexpr uintptr_t OFF_WORLD_CAMERA_MGR       = 0x2F470;
constexpr uintptr_t OFF_WORLD_UI_MGR           = 0x2F480;
constexpr uintptr_t OFF_WORLD_NITROUS_ARRAY    = 0x264F0;

constexpr uintptr_t OFF_UI_SEQ_SERVICE         = 0x47540;
constexpr uintptr_t OFF_UI_HIDE_HUD_COUNT      = 0x3254;

constexpr uintptr_t OFF_VSM_PLAYER_SLOT_IDX    = 0xA6B4;
constexpr uintptr_t OFF_VSM_PLAYER_INFO_PTRS   = 0xA5D0;
constexpr uintptr_t OFF_VSM_CAR_FROZEN_FLOAT   = 0xCBA8;

constexpr uintptr_t SIZE_NITROUS_ENTRY         = 0xC8;
constexpr uintptr_t OFF_NITROUS_AMOUNT_1       = 0x10;
constexpr uintptr_t OFF_NITROUS_AMOUNT_2       = 0x14;
constexpr uintptr_t OFF_NITROUS_STATE          = 0x6C; // 0 = idle, 1 = burn, 2 = powershot
constexpr uintptr_t OFF_NITROUS_INFINITE_BOOL  = 0xC0;

constexpr uintptr_t OFF_CAM_POS_VEC4           = 0x140; // [CameraSys+4] + 0x140
constexpr uintptr_t OFF_CAM_DIR_VEC4           = 0x130; // [CameraSys+4] + 0x130

// --- Engine Function RVAs ---
constexpr uintptr_t RVA_FN_GET_PLAYER_SLOT     = 0x002BF330; // 0x006BF330 (__thiscall on VehicleSlotMgr)
constexpr uintptr_t RVA_FN_CLEAN_AND_REPAIR    = 0x002926B0; // 0x006926B0 (cdecl void())
constexpr uintptr_t RVA_FN_LOAD_CUSTOM_ROLLOUT = 0x00291050; // 0x00691050 (__thiscall on RolloutMgr, (uint32_t vehId) -> bool)
constexpr uintptr_t RVA_FN_CHANGE_RACE_CAR_EX  = 0x002C2020; // 0x006C2020 (__thiscall on PlayerSlot*, (uint32_t vehId, int unk, const void* rollout))
constexpr uintptr_t RVA_FN_CHANGE_RACE_CAR     = 0x002C7950; // 0x006C7950 (__thiscall on PlayerSlot*, (uint32_t vehId, int unk0))
constexpr uintptr_t RVA_FN_REFRESH_UPGRADES    = 0x002CA4F0; // 0x006CA4F0 (__thiscall on PlayerSlot*)
constexpr uintptr_t RVA_FN_SPAWN_VEHICLE       = 0x002CD550; // 0x006CD550 (__thiscall on PlayerSlot*, (uint32_t vehId, int unk, Vec4* pos, Vec4* rot))
constexpr uintptr_t OFF_ROLLOUT_CUSTOM_DATA    = 0x8C9C;
constexpr uintptr_t RVA_FN_GET_VEHICLE_BY_IDX  = 0x00171160; // 0x00571160 (__thiscall on VehicleMgr)
constexpr uintptr_t RVA_FN_GET_TIME_OF_DAY     = 0x0043C7B0; // 0x0083C7B0 (__thiscall on EnvMgr)
constexpr uintptr_t RVA_FN_SET_TIME_OF_DAY     = 0x00447780; // 0x00847780 (__thiscall on EnvMgr)
constexpr uintptr_t RVA_FN_SET_CAMERA_FOV      = 0x00443CA0; // 0x00843CA0 (__thiscall on CameraMgr, (int, int, float))
constexpr uintptr_t RVA_FN_TRANSITION_CAM_LOC  = 0x00443BA0; // 0x00843BA0 (__thiscall on CameraMgr, (int, const CameraTransitionLoc*, const CameraTransitionLoc*, float, int))
constexpr uintptr_t RVA_FN_SET_CAM_TRANSITION  = 0x00443C40; // 0x00843C40 (__thiscall on CameraMgr, (int, const CameraTransitionLoc*))
constexpr uintptr_t RVA_FN_SNAP_CAM_BEHIND     = 0x00443CF0; // 0x00843CF0 (__thiscall on CameraMgr, (int))
constexpr uintptr_t RVA_FN_APPLY_COLOUR_BY_ID  = 0x0028C480; // 0x0068C480 (__thiscall on RolloutMgr, (uint32_t colourId))
constexpr uintptr_t RVA_FN_REMOVE_ALL_COPS     = 0x002795C0; // 0x006795C0 (cdecl void())
constexpr uintptr_t RVA_FN_STOP_TRAFFIC        = 0x004461B0; // 0x008461B0 (__thiscall on TrafficMgr)
constexpr uintptr_t RVA_FN_START_TRAFFIC       = 0x00446270; // 0x00846270 (__thiscall on TrafficMgr)
constexpr uintptr_t RVA_FN_SET_TRAFFIC_DENSITY = 0x00445FB0; // 0x00845FB0 (__thiscall on TrafficMgr, (uint8_t enabled, float density))
constexpr uintptr_t RVA_FN_SEND_VEH_CMD        = 0x0029A5E0; // 0x0069A5E0 (__thiscall on [0x010EDB2C]+0x10, (void* cmd))

// --- Detour Hook Targets ---
constexpr uintptr_t RVA_FN_FRAME_TIMER_STEP    = 0x006C82B0; // 0x00AC82B0 (10 stolen bytes)

struct alignas(16) Vec4 {
    float x, y, z, w;
};

struct alignas(16) CameraTransitionLoc {
    Vec4    pos;
    Vec4    dir;
    uint8_t snap;
    uint8_t pad[15];
};

inline bool IsReadable(const void* ptr, size_t bytes = 4) {
    if (!ptr) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(ptr, &mbi, sizeof(mbi))) return false;
    if (mbi.State != MEM_COMMIT) return false;
    if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) return false;
    constexpr DWORD kReadable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                                PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
    if (!(mbi.Protect & kReadable)) return false;
    uintptr_t start = reinterpret_cast<uintptr_t>(ptr);
    uintptr_t end   = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
    return (start + bytes) <= end;
}

inline uintptr_t ReadPtr(uintptr_t rva) {
    auto* p = Ptr<uintptr_t*>(rva);
    if (!IsReadable(p)) return 0;
    return *p;
}

inline uintptr_t GetGameWorld() {
    uintptr_t w = ReadPtr(RVA_GAME_WORLD);
    return w ? w : ReadPtr(RVA_GAME_WORLD_2);
}

inline uintptr_t GetGameWorld2() {
    uintptr_t w = ReadPtr(RVA_GAME_WORLD_2);
    return w ? w : ReadPtr(RVA_GAME_WORLD);
}

inline uintptr_t GetVehicleSlotMgr() {
    uintptr_t world = GetGameWorld();
    if (!world || !IsReadable(reinterpret_cast<void*>(world + OFF_WORLD_VEHICLE_SLOT_MGR))) return 0;
    return *reinterpret_cast<uintptr_t*>(world + OFF_WORLD_VEHICLE_SLOT_MGR);
}

inline int GetLocalPlayerSlotIndex() {
    uintptr_t vsm = GetVehicleSlotMgr();
    if (!vsm || !IsReadable(reinterpret_cast<void*>(vsm + OFF_VSM_PLAYER_SLOT_IDX))) return -1;
    return *reinterpret_cast<int*>(vsm + OFF_VSM_PLAYER_SLOT_IDX);
}

inline void* GetLocalPlayerVehicleSlot() {
    uintptr_t vsm = GetVehicleSlotMgr();
    if (!vsm) return nullptr;
    using Fn = void* (__thiscall*)(uintptr_t);
    return Ptr<Fn>(RVA_FN_GET_PLAYER_SLOT)(vsm);
}

inline int GetLocalPlayerVehicleIndex() {
    uintptr_t vsm = GetVehicleSlotMgr();
    int slot = GetLocalPlayerSlotIndex();
    if (!vsm || slot < 0 || slot >= 32) return -1;
    uintptr_t infoPtrAddr = vsm + OFF_VSM_PLAYER_INFO_PTRS + static_cast<uintptr_t>(slot) * 4;
    if (!IsReadable(reinterpret_cast<void*>(infoPtrAddr))) return -1;
    uintptr_t info = *reinterpret_cast<uintptr_t*>(infoPtrAddr);
    if (!info || !IsReadable(reinterpret_cast<void*>(info + 0xA0))) return -1;
    return *reinterpret_cast<int*>(info + 0xA0);
}

inline bool GetPlayerVehicleMatrix(Vec4& outRight, Vec4& outUp, Vec4& outForward, Vec4& outPos) {
    auto* vmgrPtr = Ptr<uintptr_t*>(RVA_VEHICLE_MGR);
    if (!IsReadable(vmgrPtr) || !*vmgrPtr) return false;
    int vehIdx = GetLocalPlayerVehicleIndex();
    if (vehIdx < 0) return false;

    using FnGetVeh = void* (__thiscall*)(uintptr_t, int);
    void* veh = Ptr<FnGetVeh>(RVA_FN_GET_VEHICLE_BY_IDX)(*vmgrPtr, vehIdx);
    if (!veh || !IsReadable(veh, 4)) return false;

    using FnGetMat = const float* (__thiscall*)(void*);
    void** vtable = *reinterpret_cast<void***>(veh);
    if (!IsReadable(vtable, 4)) return false;
    const float* mat = reinterpret_cast<FnGetMat>(vtable[0])(veh);
    if (!IsReadable(mat, 64)) return false;

    outRight   = { mat[0],  mat[1],  mat[2],  mat[3] };
    outUp      = { mat[4],  mat[5],  mat[6],  mat[7] };
    outForward = { mat[8],  mat[9],  mat[10], mat[11] };
    outPos     = { mat[12], mat[13], mat[14], mat[15] };
    return true;
}

inline bool GetPlayerVehicleTransform(Vec4& outPos, Vec4& outForward) {
    Vec4 right{}, up{};
    return GetPlayerVehicleMatrix(right, up, outForward, outPos);
}

inline void SetCarFrozen(bool frozen) {
    uintptr_t vsm = GetVehicleSlotMgr();
    if (!vsm || !IsReadable(reinterpret_cast<void*>(vsm + OFF_VSM_CAR_FROZEN_FLOAT))) return;
    *reinterpret_cast<float*>(vsm + OFF_VSM_CAR_FROZEN_FLOAT) = frozen ? 1.0f : 0.0f;
}

inline bool GetLocalPlayerNitrousDebug(uint32_t& outState, float& outAmount) {
    uintptr_t world = GetGameWorld();
    int slot = GetLocalPlayerSlotIndex();
    if (!world || slot < 0 || slot >= 32) return false;
    uintptr_t entry = world + OFF_WORLD_NITROUS_ARRAY + static_cast<uintptr_t>(slot) * SIZE_NITROUS_ENTRY;
    if (!IsReadable(reinterpret_cast<void*>(entry), SIZE_NITROUS_ENTRY)) return false;
    outState  = *reinterpret_cast<uint32_t*>(entry + OFF_NITROUS_STATE);
    outAmount = *reinterpret_cast<float*>(entry + OFF_NITROUS_AMOUNT_1);
    return true;
}

inline void SetInfiniteNitrous(bool enabled) {
    uintptr_t world = GetGameWorld();
    if (!world) return;

    int slot = GetLocalPlayerSlotIndex();
    if (slot < 0 || slot >= 32) return;

    uintptr_t entry = world + OFF_WORLD_NITROUS_ARRAY + static_cast<uintptr_t>(slot) * SIZE_NITROUS_ENTRY;
    if (!IsReadable(reinterpret_cast<void*>(entry), SIZE_NITROUS_ENTRY)) return;

    // Keep engine's infinite-bool at 0 so nitrous never gets stuck boosting.
    *reinterpret_cast<uint8_t*>(entry + OFF_NITROUS_INFINITE_BOOL) = 0;

    if (enabled) {
        // Only refill when nitrous is IDLE (state == 0):
        // Lets Burn/Powershot drain and stop normally, then instantly refills to 100% with no cooldown.
        uint32_t state = *reinterpret_cast<uint32_t*>(entry + OFF_NITROUS_STATE);
        if (state == 0) {
            *reinterpret_cast<float*>(entry + OFF_NITROUS_AMOUNT_1) = 100.0f;
            *reinterpret_cast<float*>(entry + OFF_NITROUS_AMOUNT_2) = 100.0f;
        }
    }
}

inline void CleanAndRepairLocalVehicle() {
    if (!GetGameWorld2()) return;
    using FnClean = void(__cdecl*)();
    Ptr<FnClean>(RVA_FN_CLEAN_AND_REPAIR)();
}

inline uintptr_t GetRolloutMgr() {
    uintptr_t world = GetGameWorld2();
    if (!world || !IsReadable(reinterpret_cast<void*>(world + OFF_WORLD_ROLLOUT_MGR))) return 0;
    return *reinterpret_cast<uintptr_t*>(world + OFF_WORLD_ROLLOUT_MGR);
}

inline void ChangeLocalPlayerVehicle(uint32_t vehicleId) {
    void* slotPtr = GetLocalPlayerVehicleSlot();
    if (!slotPtr) return;

    const void* customRollout = nullptr;
    uintptr_t rm = GetRolloutMgr();
    if (rm && IsReadable(reinterpret_cast<void*>(rm + OFF_ROLLOUT_CUSTOM_DATA), 0xAC)) {
        using FnLoadRollout = bool(__thiscall*)(uintptr_t, uint32_t);
        if (Ptr<FnLoadRollout>(RVA_FN_LOAD_CUSTOM_ROLLOUT)(rm, vehicleId)) {
            customRollout = reinterpret_cast<const void*>(rm + OFF_ROLLOUT_CUSTOM_DATA);
        }
    }

    using FnChangeEx = void(__thiscall*)(void*, uint32_t, int, const void*);
    Ptr<FnChangeEx>(RVA_FN_CHANGE_RACE_CAR_EX)(slotPtr, vehicleId, 0, customRollout);

    using FnRefresh = void(__thiscall*)(void*);
    Ptr<FnRefresh>(RVA_FN_REFRESH_UPGRADES)(slotPtr);
}

inline void SpawnLocalPlayerVehicle(uint32_t vehicleId) {
    void* slotPtr = GetLocalPlayerVehicleSlot();
    if (!slotPtr) return;
    alignas(16) static Vec4 s_pos{};
    alignas(16) static Vec4 s_fwd{};
    alignas(16) static Vec4 s_rot{ 0.0f, 0.0f, 0.0f, 1.0f };
    if (!GetPlayerVehicleTransform(s_pos, s_fwd)) return;
    using FnSpawn = void(__thiscall*)(void*, uint32_t, int, const Vec4*, const Vec4*);
    Ptr<FnSpawn>(RVA_FN_SPAWN_VEHICLE)(slotPtr, vehicleId, 0, &s_pos, &s_rot);

    using FnRefresh = void(__thiscall*)(void*);
    Ptr<FnRefresh>(RVA_FN_REFRESH_UPGRADES)(slotPtr);
}

inline void CollectAllPaintColourIds(std::vector<uint32_t>& outIds) {
    outIds.clear();
    uintptr_t rm = GetRolloutMgr();
    if (!rm || !IsReadable(reinterpret_cast<void*>(rm + 0x1B0), 8)) return;

    uintptr_t a    = *reinterpret_cast<uintptr_t*>(rm + 0x1B0);
    uintptr_t base = *reinterpret_cast<uintptr_t*>(rm + 0x1B4);
    if (!a || !IsReadable(reinterpret_cast<void*>(a + 0x28))) return;

    uint32_t off = *reinterpret_cast<uint32_t*>(a + 0x28);
    uintptr_t table = base + off;
    if (!IsReadable(reinterpret_cast<void*>(table + 0x10), 8)) return;

    uint16_t groupCount = *reinterpret_cast<uint16_t*>(table + 0x14);
    uintptr_t groupsArr = *reinterpret_cast<uintptr_t*>(table + 0x10);
    if (!groupsArr || groupCount == 0 || groupCount > 512) return;

    for (uint16_t i = 0; i < groupCount; ++i) {
        if (!IsReadable(reinterpret_cast<void*>(groupsArr + i * 4))) continue;
        uintptr_t grp = *reinterpret_cast<uintptr_t*>(groupsArr + i * 4);
        if (!grp || !IsReadable(reinterpret_cast<void*>(grp + 0x10), 8)) continue;

        uint8_t colCount = *reinterpret_cast<uint8_t*>(grp + 0x14);
        uintptr_t colArr = *reinterpret_cast<uintptr_t*>(grp + 0x10);
        if (!colArr || colCount == 0) continue;

        for (uint8_t j = 0; j < colCount; ++j) {
            if (!IsReadable(reinterpret_cast<void*>(colArr + j * 4))) continue;
            uintptr_t col = *reinterpret_cast<uintptr_t*>(colArr + j * 4);
            if (!col || !IsReadable(reinterpret_cast<void*>(col + 0x14))) continue;
            uint32_t id = *reinterpret_cast<uint32_t*>(col + 0x14);
            if (id != 0) outIds.push_back(id);
        }
    }
}

inline void ApplyPaintByColourId(uint32_t colourId) {
    uintptr_t rm = GetRolloutMgr();
    if (!rm || colourId == 0) return;
    using FnApply = void(__thiscall*)(uintptr_t, uint32_t);
    Ptr<FnApply>(RVA_FN_APPLY_COLOUR_BY_ID)(rm, colourId);
}

inline void RemoveAllCopsAndResetHeat() {
    uintptr_t world2 = GetGameWorld2();
    if (world2) {
        using FnRemoveCops = void(__cdecl*)();
        Ptr<FnRemoveCops>(RVA_FN_REMOVE_ALL_COPS)();
    }
    uintptr_t slotPtr = reinterpret_cast<uintptr_t>(GetLocalPlayerVehicleSlot());
    if (slotPtr && IsReadable(reinterpret_cast<void*>(slotPtr + 0x3D8), 20)) {
        *reinterpret_cast<float*>(slotPtr + 0x3D8) = 0.0f;
        *reinterpret_cast<float*>(slotPtr + 0x3DC) = 0.0f;
        *reinterpret_cast<float*>(slotPtr + 0x3E8) = 0.0f;
    }
}

inline void SetTrafficEnabled(bool enabled) {
    uintptr_t world = GetGameWorld();
    if (!world) return;
    uintptr_t trafficMgr = world + OFF_WORLD_TRAFFIC_MGR;
    using FnDensity = void(__thiscall*)(uintptr_t, uint8_t, float);
    using FnToggle  = void(__thiscall*)(uintptr_t);
    Ptr<FnDensity>(RVA_FN_SET_TRAFFIC_DENSITY)(trafficMgr, enabled ? 1 : 0, enabled ? 1.0f : 0.0f);
    if (enabled) {
        Ptr<FnToggle>(RVA_FN_START_TRAFFIC)(trafficMgr);
    } else {
        Ptr<FnToggle>(RVA_FN_STOP_TRAFFIC)(trafficMgr);
    }
}

inline void SetLocalPlayerInvulnerable(bool invuln) {
    uintptr_t cmdq = ReadPtr(RVA_VEHICLE_CMDQ);
    int vehIdx = GetLocalPlayerVehicleIndex();
    if (!cmdq || vehIdx < 0) return;

    struct VehCmd {
        uint32_t type;
        uint32_t unk;
        uint32_t arg1;
        uint32_t arg2;
    };
    using FnSend = void(__thiscall*)(uintptr_t, const VehCmd*);

    VehCmd cmdInvuln{ 0x1Fu, 0u, static_cast<uint32_t>(invuln ? 1 : 0), static_cast<uint32_t>(vehIdx) };
    Ptr<FnSend>(RVA_FN_SEND_VEH_CMD)(cmdq + 0x10, &cmdInvuln);

    VehCmd cmdDamage{ 0x1Eu, 0u, static_cast<uint32_t>(vehIdx), static_cast<uint32_t>(invuln ? 0 : 1) };
    Ptr<FnSend>(RVA_FN_SEND_VEH_CMD)(cmdq + 0x10, &cmdDamage);
}

inline bool GetTimeOfDayHours(float& outHours) {
    uintptr_t world2 = GetGameWorld2();
    uintptr_t envSys = ReadPtr(RVA_ENV_SYS);
    if (!world2 || !envSys || !IsReadable(reinterpret_cast<void*>(envSys + 4))) return false;
    uintptr_t envObj = *reinterpret_cast<uintptr_t*>(envSys + 4);
    if (!envObj || !IsReadable(reinterpret_cast<void*>(envObj + 0x1B604), 0x20)) return false;

    float t0 = 0.0f, t1 = 0.0f, t2 = 0.0f, t3 = 0.0f, t5 = 0.0f;
    uint32_t flags = 0;
    using FnGetTod = void(__thiscall*)(uintptr_t, float*, float*, float*, float*, uint32_t*, float*);
    Ptr<FnGetTod>(RVA_FN_GET_TIME_OF_DAY)(world2 + OFF_WORLD_ENV_MGR, &t0, &t1, &t2, &t3, &flags, &t5);
    outHours = t0 / 3600.0f;
    while (outHours < 0.0f) outHours += 24.0f;
    while (outHours >= 24.0f) outHours -= 24.0f;
    return true;
}

inline bool SetTimeOfDayHours(float hours) {
    uintptr_t world2 = GetGameWorld2();
    uintptr_t envSys = ReadPtr(RVA_ENV_SYS);
    uintptr_t envCmd = ReadPtr(RVA_ENV_CMDQ);
    if (!world2 || !envSys || !envCmd) return false;
    if (!IsReadable(reinterpret_cast<void*>(envSys + 4))) return false;
    uintptr_t envObj = *reinterpret_cast<uintptr_t*>(envSys + 4);
    if (!envObj || !IsReadable(reinterpret_cast<void*>(envObj + 0x1B604), 0x20)) return false;

    while (hours < 0.0f) hours += 24.0f;
    while (hours >= 24.0f) hours -= 24.0f;

    float t0 = 0.0f, t1 = 0.0f, t2 = 0.0f, t3 = 0.0f, t5 = 0.0f;
    uint32_t flags = 0;
    using FnGetTod = void(__thiscall*)(uintptr_t, float*, float*, float*, float*, uint32_t*, float*);
    Ptr<FnGetTod>(RVA_FN_GET_TIME_OF_DAY)(world2 + OFF_WORLD_ENV_MGR, &t0, &t1, &t2, &t3, &flags, &t5);

    t0 = hours * 3600.0f;
    using FnSetTod = void(__thiscall*)(uintptr_t, float, float, float, float, uint32_t, float);
    Ptr<FnSetTod>(RVA_FN_SET_TIME_OF_DAY)(world2 + OFF_WORLD_ENV_MGR, t0, t1, t2, t3, flags, t5);
    return true;
}

inline void LockTimeOfDayDirect(float hours) {
    uintptr_t envSys = ReadPtr(RVA_ENV_SYS);
    if (!envSys || !IsReadable(reinterpret_cast<void*>(envSys + 4))) return;
    uintptr_t envObj = *reinterpret_cast<uintptr_t*>(envSys + 4);
    if (!envObj || !IsReadable(reinterpret_cast<void*>(envObj + 0x1B604), 4)) return;

    while (hours < 0.0f) hours += 24.0f;
    while (hours >= 24.0f) hours -= 24.0f;
    *reinterpret_cast<float*>(envObj + 0x1B604) = hours * 3600.0f;
}

inline int* GetHideHudRequestCounter() {
    uintptr_t world2 = GetGameWorld2();
    if (!world2 || !IsReadable(reinterpret_cast<void*>(world2 + OFF_WORLD_UI_MGR))) return nullptr;
    uintptr_t uiMgr = *reinterpret_cast<uintptr_t*>(world2 + OFF_WORLD_UI_MGR);
    if (!uiMgr || !IsReadable(reinterpret_cast<void*>(uiMgr + OFF_UI_SEQ_SERVICE))) return nullptr;
    uintptr_t uiSeq = *reinterpret_cast<uintptr_t*>(uiMgr + OFF_UI_SEQ_SERVICE);
    if (!uiSeq || !IsReadable(reinterpret_cast<void*>(uiSeq + OFF_UI_HIDE_HUD_COUNT))) return nullptr;
    return reinterpret_cast<int*>(uiSeq + OFF_UI_HIDE_HUD_COUNT);
}

inline bool GetCameraState(Vec4& outPos, Vec4& outDir) {
    auto* camSysPtr = Ptr<uintptr_t*>(RVA_CAMERA_SYS);
    if (!IsReadable(camSysPtr) || !*camSysPtr) return false;
    uintptr_t camObjAddr = *camSysPtr + 4;
    if (!IsReadable(reinterpret_cast<void*>(camObjAddr))) return false;
    uintptr_t camObj = *reinterpret_cast<uintptr_t*>(camObjAddr);
    if (!IsReadable(reinterpret_cast<void*>(camObj + OFF_CAM_POS_VEC4), 16)) return false;
    if (!IsReadable(reinterpret_cast<void*>(camObj + OFF_CAM_DIR_VEC4), 16)) return false;

    outDir = *reinterpret_cast<Vec4*>(camObj + OFF_CAM_DIR_VEC4);
    outPos = *reinterpret_cast<Vec4*>(camObj + OFF_CAM_POS_VEC4);
    return true;
}

inline uintptr_t GetCameraMgr() {
    uintptr_t world = GetGameWorld();
    if (!world || !IsReadable(reinterpret_cast<void*>(world + OFF_WORLD_CAMERA_MGR))) return 0;
    return *reinterpret_cast<uintptr_t*>(world + OFF_WORLD_CAMERA_MGR);
}

inline void TransitionCameraToLocation(const Vec4& pos, const Vec4& dir, float duration = 0.0f) {
    uintptr_t camMgr = GetCameraMgr();
    if (!camMgr) return;

    alignas(16) static CameraTransitionLoc s_loc{};
    s_loc.pos  = { pos.x, pos.y, pos.z, 1.0f };
    s_loc.dir  = { dir.x, dir.y, dir.z, 0.0f };
    s_loc.snap = 1;

    using FnTrans = void(__thiscall*)(uintptr_t, int, const CameraTransitionLoc*, const CameraTransitionLoc*, float, int);
    Ptr<FnTrans>(RVA_FN_TRANSITION_CAM_LOC)(camMgr, 0, &s_loc, &s_loc, duration, 0);
}

inline void SetCameraTransitionLocation(const Vec4& pos, const Vec4& dir) {
    uintptr_t camMgr = GetCameraMgr();
    if (!camMgr) return;

    alignas(16) static CameraTransitionLoc s_loc{};
    s_loc.pos  = { pos.x, pos.y, pos.z, 1.0f };
    s_loc.dir  = { -dir.x, -dir.y, -dir.z, 0.0f };
    s_loc.snap = 1;

    using FnSetCam = void(__thiscall*)(uintptr_t, int, const CameraTransitionLoc*);
    Ptr<FnSetCam>(RVA_FN_SET_CAM_TRANSITION)(camMgr, 0, &s_loc);
}

inline void TransitionCameraToGameplay() {
    uintptr_t camMgr = GetCameraMgr();
    if (!camMgr) return;

    alignas(16) static CameraTransitionLoc s_loc{};
    s_loc.pos  = { 0.0f, 0.0f, 0.0f, 1.0f };
    s_loc.dir  = { 0.0f, 0.0f, 1.0f, 0.0f };
    s_loc.snap = 0;

    using FnTrans = void(__thiscall*)(uintptr_t, int, const CameraTransitionLoc*, const CameraTransitionLoc*, float, int);
    Ptr<FnTrans>(RVA_FN_TRANSITION_CAM_LOC)(camMgr, 0, &s_loc, &s_loc, 0.0f, 1);

    using FnSnap = void(__thiscall*)(uintptr_t, int);
    Ptr<FnSnap>(RVA_FN_SNAP_CAM_BEHIND)(camMgr, 0);
}

inline void SetCameraFov(float fovDeg) {
    uintptr_t camMgr = GetCameraMgr();
    if (!camMgr) return;
    using FnSetFov = void(__thiscall*)(uintptr_t, int, int, float);
    Ptr<FnSetFov>(RVA_FN_SET_CAMERA_FOV)(camMgr, 0, 1, fovDeg);
}

} // namespace GameOffsets
