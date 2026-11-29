#include "menu.h"
#include "features.h"
#include "game_offsets.h"
#include "vehicle_list.h"
#include "imgui.h"
#include <cctype>
#include <cstdio>
#include <cstring>

namespace {

bool ContainsCaseInsensitive(const char* haystack, const char* needle) {
    if (!needle || needle[0] == '\0') return true;
    for (const char* h = haystack; *h; ++h) {
        const char* a = h;
        const char* b = needle;
        while (*a && *b && std::tolower(static_cast<unsigned char>(*a)) == std::tolower(static_cast<unsigned char>(*b))) {
            ++a;
            ++b;
        }
        if (*b == '\0') return true;
    }
    return false;
}

void StatusPill(const char* label, bool active) {
    ImVec4 bg = active
        ? ImVec4(0.118f, 0.275f, 0.510f, 1.00f)
        : ImVec4(0.086f, 0.106f, 0.133f, 1.00f);
    ImVec4 fg = active
        ? ImVec4(0.933f, 0.957f, 1.000f, 1.00f)
        : ImVec4(0.478f, 0.525f, 0.584f, 1.00f);

    ImGui::PushStyleColor(ImGuiCol_Button, bg);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, bg);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, bg);
    ImGui::PushStyleColor(ImGuiCol_Text, fg);
    ImGui::SmallButton(label);
    ImGui::PopStyleColor(4);
}

void SectionHeader(const char* title) {
    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.376f, 0.647f, 0.980f, 1.00f), "%s", title);
    ImGui::Separator();
}

} // namespace

namespace Menu {

void ApplyTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding    = 6.0f;
    style.ChildRounding     = 5.0f;
    style.FrameRounding     = 4.0f;
    style.GrabRounding      = 4.0f;
    style.TabRounding       = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.WindowBorderSize  = 1.0f;
    style.ChildBorderSize   = 1.0f;
    style.FrameBorderSize   = 1.0f;
    style.WindowPadding     = ImVec2(14.0f, 12.0f);
    style.FramePadding      = ImVec2(10.0f, 5.0f);
    style.ItemSpacing       = ImVec2(8.0f, 7.0f);

    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg]         = ImVec4(0.043f, 0.055f, 0.078f, 0.97f); // #0B0E14
    c[ImGuiCol_ChildBg]          = ImVec4(0.067f, 0.086f, 0.125f, 1.00f); // #111620
    c[ImGuiCol_PopupBg]          = ImVec4(0.067f, 0.086f, 0.125f, 0.98f);
    c[ImGuiCol_Border]           = ImVec4(0.169f, 0.204f, 0.267f, 1.00f); // #2B3444
    c[ImGuiCol_FrameBg]          = ImVec4(0.086f, 0.110f, 0.157f, 1.00f); // #161C28
    c[ImGuiCol_FrameBgHovered]   = ImVec4(0.125f, 0.161f, 0.227f, 1.00f);
    c[ImGuiCol_FrameBgActive]    = ImVec4(0.165f, 0.212f, 0.294f, 1.00f);
    c[ImGuiCol_TitleBg]          = ImVec4(0.043f, 0.055f, 0.078f, 1.00f);
    c[ImGuiCol_TitleBgActive]    = ImVec4(0.059f, 0.078f, 0.114f, 1.00f);
    c[ImGuiCol_CheckMark]        = ImVec4(0.231f, 0.510f, 0.965f, 1.00f); // #3B82F6
    c[ImGuiCol_SliderGrab]       = ImVec4(0.231f, 0.510f, 0.965f, 1.00f);
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.376f, 0.647f, 0.980f, 1.00f);
    c[ImGuiCol_Button]           = ImVec4(0.106f, 0.137f, 0.196f, 1.00f);
    c[ImGuiCol_ButtonHovered]    = ImVec4(0.231f, 0.510f, 0.965f, 0.85f);
    c[ImGuiCol_ButtonActive]     = ImVec4(0.145f, 0.388f, 0.922f, 1.00f);
    c[ImGuiCol_Tab]              = ImVec4(0.075f, 0.098f, 0.141f, 1.00f);
    c[ImGuiCol_TabHovered]       = ImVec4(0.231f, 0.510f, 0.965f, 0.70f);
    c[ImGuiCol_TabSelected]      = ImVec4(0.231f, 0.510f, 0.965f, 1.00f);
    c[ImGuiCol_Header]           = ImVec4(0.125f, 0.161f, 0.227f, 1.00f);
    c[ImGuiCol_HeaderHovered]    = ImVec4(0.231f, 0.510f, 0.965f, 0.45f);
    c[ImGuiCol_HeaderActive]     = ImVec4(0.231f, 0.510f, 0.965f, 0.75f);
    c[ImGuiCol_Text]             = ImVec4(0.910f, 0.933f, 0.961f, 1.00f);
    c[ImGuiCol_TextDisabled]     = ImVec4(0.518f, 0.569f, 0.643f, 1.00f);
    c[ImGuiCol_Separator]        = ImVec4(0.169f, 0.204f, 0.267f, 1.00f);
}

void Render() {
    auto& st = Features::State();
    if (!st.menuOpen) return;

    ImGui::SetNextWindowSize(ImVec2(580.0f, 570.0f), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("MW2012 Open Mod Menu  |  Made by sensin (Akasensin on GitHub)", &st.menuOpen)) {
        ImGui::End();
        return;
    }

    ImGui::TextDisabled("%.1f FPS", ImGui::GetIO().Framerate);
    ImGui::SameLine(); StatusPill("NITRO",  st.unlimitedNitrous);
    ImGui::SameLine(); StatusPill("CLEAN",  st.alwaysClean);
    ImGui::SameLine(); StatusPill("RAINBOW",st.rainbowMode);
    ImGui::SameLine(); StatusPill("PHOTO",  st.photoModeEnabled);
    ImGui::SameLine(); StatusPill("FPS",    st.fpsCamEnabled);
    ImGui::SameLine(); StatusPill("NOCOPS", st.noPoliceEnabled);
    ImGui::SameLine(); StatusPill("NOTRAF", st.noTrafficEnabled);
    ImGui::SameLine(); StatusPill("TIME",   st.lockTimeOfDay);
    ImGui::Separator();

    const float footerHeight = 28.0f;
    if (ImGui::BeginChild("MainContent", ImVec2(0, -footerHeight), false)) {
        if (ImGui::BeginTabBar("MainTabs")) {
            if (ImGui::BeginTabItem("Gameplay")) {
                SectionHeader("Vehicle Boost & Maintenance");
                ImGui::Checkbox("Unlimited Nitrous [F3]", &st.unlimitedNitrous);
                ImGui::Checkbox("Always Clean & Repaired [F4]", &st.alwaysClean);
                ImGui::SameLine();
                if (ImGui::Button("Clean & Repair Now")) {
                    st.cleanNowRequested = true;
                }
                ImGui::Checkbox("No Crash Cam (Invulnerable) [F12]", &st.noCrashCam);

                SectionHeader("Rainbow Paint");
                ImGui::Checkbox("Rainbow Paint Mode [F6]", &st.rainbowMode);
                ImGui::SameLine();
                if (ImGui::Button("Next Paint")) {
                    st.stepPaintOnce = true;
                }
                ImGui::SliderFloat("Cycle Speed (steps/s)", &st.rainbowSpeed, 1.0f, 25.0f, "%.1f");
                ImGui::TextDisabled("Loaded Paints: %u  |  Active ID: 0x%08X", st.rainbowFoundCount, st.lastAppliedColour);

                SectionHeader("FPS Limit & INI Config (MW2012_ModMenu.ini)");
                ImGui::Checkbox("Enable Custom FPS Limit / Unlock [F8]", &st.unlockFps);
                ImGui::SliderInt("Target FPS (0 = Uncapped)", &st.targetFps, 0, 240);
                if (ImGui::Button("Save INI")) {
                    Features::SaveIni();
                }
                ImGui::SameLine();
                if (ImGui::Button("Reload INI")) {
                    Features::LoadIni();
                }
                ImGui::SameLine();
                ImGui::TextDisabled("Tip: Set 70 in INI for 70Hz.");

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("World")) {
                SectionHeader("Police & Pursuit");
                ImGui::Checkbox("No Police (Zero Heat + Remove Cops) [F10]", &st.noPoliceEnabled);
                if (ImGui::Button("Clear Heat & Remove Cops Now")) {
                    st.clearCopsNow = true;
                }
                ImGui::TextDisabled("Keeps heat at 0 and periodically clears active cop units.");

                SectionHeader("Traffic");
                ImGui::Checkbox("No Traffic (Disable NPC Cars) [F11]", &st.noTrafficEnabled);
                ImGui::TextDisabled("Sets traffic density to 0 and stops ambient traffic spawning.");

                SectionHeader("Time of Day");
                if (ImGui::SliderFloat("Time (Hours)", &st.timeOfDayHours, 0.0f, 23.99f, "%.2f h")) {
                    st.applyTimeNow = true;
                }
                ImGui::Checkbox("Lock Time of Day", &st.lockTimeOfDay);
                ImGui::SameLine();
                if (ImGui::Button("Apply Time")) {
                    st.applyTimeNow = true;
                }
                if (ImGui::Button("Dawn (06:00)"))   { st.timeOfDayHours = 6.0f;  st.applyTimeNow = true; }
                ImGui::SameLine();
                if (ImGui::Button("Noon (12:00)"))   { st.timeOfDayHours = 12.0f; st.applyTimeNow = true; }
                ImGui::SameLine();
                if (ImGui::Button("Sunset (18:30)")) { st.timeOfDayHours = 18.5f; st.applyTimeNow = true; }
                ImGui::SameLine();
                if (ImGui::Button("Night (00:00)"))  { st.timeOfDayHours = 0.0f;  st.applyTimeNow = true; }
                ImGui::TextDisabled("Change day/night lighting and optionally lock it at the chosen hour.");

                SectionHeader("Game Language");
                if (ImGui::Checkbox("Enable Official Arabic UI (Requires Game Restart)", &st.enableArabic)) {
                    Features::SaveIni();
                    Features::SetStatus("Arabic UI %s in INI - restart game to apply.", st.enableArabic ? "enabled" : "disabled");
                }
                ImGui::TextDisabled("Unlocks the hidden official Arabic translation & RTL font (saves to INI).");

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Car Spawner")) {
                SectionHeader("Spawn / Swap Vehicle");
                ImGui::Checkbox("Use SpawnVehicle (vs ChangeRaceCar)", &st.useSpawnAtPos);

                int customId = static_cast<int>(st.customVehicleId);
                if (ImGui::InputInt("Custom Vehicle ID", &customId)) {
                    if (customId > 0) st.customVehicleId = static_cast<uint32_t>(customId);
                }
                ImGui::SameLine();
                if (ImGui::Button("Spawn ID")) {
                    st.pendingSpawnVehicleId = st.customVehicleId;
                }

                ImGui::InputTextWithHint("##veh_search", "Filter by vehicle ID...", st.vehicleSearch, sizeof(st.vehicleSearch));

                ImGui::BeginChild("VehicleListBox", ImVec2(0, -1), true);
                for (size_t i = 0; i < kVehicleCount; ++i) {
                    char buf[96];
                    std::snprintf(buf, sizeof(buf), "%s (ID: %u)", kVehicleList[i].label, kVehicleList[i].id);
                    if (!ContainsCaseInsensitive(buf, st.vehicleSearch)) continue;
                    if (ImGui::Selectable(buf)) {
                        st.customVehicleId = kVehicleList[i].id;
                        st.pendingSpawnVehicleId = kVehicleList[i].id;
                    }
                }
                ImGui::EndChild();

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Camera / Photo")) {
                SectionHeader("Photo Mode");
                if (ImGui::Checkbox("Enable Photo Mode [F5]", &st.photoModeEnabled)) {
                    if (st.photoModeEnabled) st.fpsCamEnabled = false;
                }
                ImGui::Checkbox("Freeze Car in Photo Mode", &st.photoFreezeCar);
                ImGui::SameLine();
                ImGui::Checkbox("Hide HUD in Photo Mode", &st.photoHideHud);
                ImGui::Checkbox("Hide Game HUD (Manual)", &st.hideHudManual);
                ImGui::TextDisabled("Close menu (Insert/F1): WASD move, E/Q up/down, Arrows look.");
                ImGui::SliderFloat("Photo Camera Speed (m/s)", &st.photoMoveSpeed, 2.0f, 100.0f, "%.1f");

                ImGui::Checkbox("Hide Menu During Capture", &st.hideMenuOnCapture);
                ImGui::SameLine();
                if (ImGui::Button("Save Photo (PNG) [F9]")) {
                    st.savePhotoRequested   = true;
                    st.capturePrepareFrames = 3;
                }
                ImGui::TextDisabled("Hides game HUD + menu and saves PNG to MW2012_Screenshots/.");

                SectionHeader("FPS Camera Mode (Cockpit / Hood)");
                if (ImGui::Checkbox("Enable FPS Camera Mode [F7]", &st.fpsCamEnabled)) {
                    if (st.fpsCamEnabled) st.photoModeEnabled = false;
                }
                ImGui::SliderFloat("Forward Offset", &st.fpsForwardOff, -2.0f, 3.0f, "%.2f");
                ImGui::SliderFloat("Height Offset",  &st.fpsUpOff,      0.2f, 2.5f, "%.2f");
                ImGui::SliderFloat("Side Offset",    &st.fpsRightOff,  -1.5f, 1.5f, "%.2f");

                SectionHeader("Field of View");
                ImGui::Checkbox("Override Camera FOV", &st.photoFovOverride);
                ImGui::SliderFloat("Camera FOV (deg)", &st.photoFov, 15.0f, 120.0f, "%.1f");
                if (ImGui::Button("Reset FOV (60 deg)")) {
                    st.photoFov = 60.0f;
                }

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Diagnostics")) {
                SectionHeader("Hooks & Pointers");
                ImGui::Text("Frame Limiter Hook : %s", st.fpsHookInstalled ? "INSTALLED" : "FAILED");

                uintptr_t base = GameOffsets::Base();
                uintptr_t w1   = GameOffsets::ReadPtr(GameOffsets::RVA_GAME_WORLD);
                uintptr_t w2   = GameOffsets::ReadPtr(GameOffsets::RVA_GAME_WORLD_2);
                uintptr_t vsm  = GameOffsets::GetVehicleSlotMgr();
                uintptr_t rm   = GameOffsets::GetRolloutMgr();
                uintptr_t cm   = GameOffsets::GetCameraMgr();
                int slot       = GameOffsets::GetLocalPlayerSlotIndex();
                int vehIdx     = GameOffsets::GetLocalPlayerVehicleIndex();
                int* hudCnt    = GameOffsets::GetHideHudRequestCounter();

                ImGui::Text("Module Base        : 0x%08X", static_cast<unsigned>(base));
                ImGui::Text("GameWorld (870/868): 0x%08X / 0x%08X", static_cast<unsigned>(w1), static_cast<unsigned>(w2));
                ImGui::Text("VSM / Rollout / Cam: 0x%08X / 0x%08X / 0x%08X",
                    static_cast<unsigned>(vsm), static_cast<unsigned>(rm), static_cast<unsigned>(cm));
                ImGui::Text("PlayerSlot / Veh   : %d / %d", slot, vehIdx);
                uint32_t nosState = 0;
                float    nosAmt   = 0.0f;
                if (GameOffsets::GetLocalPlayerNitrousDebug(nosState, nosAmt)) {
                    ImGui::Text("Nitrous State/Amt  : %u / %.1f", nosState, nosAmt);
                }
                ImGui::Text("HideHudCounter     : %d", hudCnt ? *hudCnt : -1);

                GameOffsets::Vec4 vPos{}, vFwd{};
                if (GameOffsets::GetPlayerVehicleTransform(vPos, vFwd)) {
                    ImGui::Text("Vehicle Pos        : (%.2f, %.2f, %.2f)", vPos.x, vPos.y, vPos.z);
                } else {
                    ImGui::TextDisabled("Vehicle Pos        : <unavailable>");
                }

                SectionHeader("Crash Guard");
                ImGui::Text("Caught Exceptions  : %u (Last: 0x%08X)", st.caughtExceptions, st.lastExceptionCode);
                ImGui::Text("Loaded Paint IDs   : %u", st.rainbowFoundCount);

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Hotkeys & About")) {
                SectionHeader("Keyboard Shortcuts");
                ImGui::Text("Insert / F1 : Toggle Mod Menu");
                ImGui::Text("F3          : Toggle Unlimited Nitrous");
                ImGui::Text("F4          : Toggle Always Clean");
                ImGui::Text("F5          : Toggle Photo Mode");
                ImGui::Text("F6          : Toggle Rainbow Paint Mode");
                ImGui::Text("F7          : Toggle FPS Camera Mode");
                ImGui::Text("F8          : Toggle Custom FPS / Unlock");
                ImGui::Text("F9          : Save Clean Photo Screenshot (PNG)");
                ImGui::Text("F10         : Toggle No Police");
                ImGui::Text("F11         : Toggle No Traffic");
                ImGui::Text("F12         : Toggle No Crash Cam");
                ImGui::Separator();
                ImGui::Text("Made by sensin (Akasensin on GitHub)");
                ImGui::TextDisabled("Open-source MIT Mod Menu for NFS: Most Wanted (2012)");
                ImGui::TextDisabled("Target: NFS13.exe v1.4.0.0 (32-bit DX11)");
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::TextDisabled("Status: %s", st.lastStatusMsg);

    ImGui::End();
}

} // namespace Menu
