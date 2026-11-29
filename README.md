# MW2012 Open Mod Menu (`NFS13.exe` v1.4.0.0)

**Made by sensin (`Akasensin` on GitHub)** | Open-Source MIT License

> [!CAUTION]
> **UNOFFICIAL MOD NOTICE / ØªÙ†Ø¨ÙŠÙ‡ Ù‡Ø§Ù… Ø¬Ø¯Ø§Ù‹:**
> - This is an **unofficial**, community-made, **open-source (MIT)** mod menu for *Need for Speed: Most Wanted (2012)*.
> - **Single-Player Only:** This mod does **NOT** include or enable any Multiplayer (MP) functions.
> - You **must own and buy a legitimate copy** of the game to use this mod.
> - This repository contains **NO game files, NO game assets, and NO reverse-engineered proprietary assets** â€” only original C++ source code and Dear ImGui.
>
> - Ø¯Ù‡ **Ù…ÙˆØ¯ ØºÙŠØ± Ø±Ø³Ù…ÙŠ** ÙˆÙ…ÙØªÙˆØ­ Ø§Ù„Ù…ØµØ¯Ø± (Ø±Ø®ØµØ© MIT) Ù„Ù„Ø¹Ø¨Ø© *Need for Speed: Most Wanted (2012)*.
> - **Ù„Ù„Ø¹Ø¨ Ø§Ù„ÙØ±Ø¯ÙŠ ÙÙ‚Ø· (Single-Player):** Ø§Ù„Ù…ÙˆØ¯ **Ù„Ø§ ÙŠØ¶ÙŠÙ Ø£Ùˆ ÙŠØ¯Ø¹Ù… Ø£ÙŠ Ù…Ù…ÙŠØ²Ø§Øª Ù„Ù„Ù…Ø§Ù„ØªÙŠ Ø¨Ù„Ø§ÙŠØ± (MP)**.
> - **Ù„Ø§Ø²Ù… ØªØ´ØªØ±ÙŠ Ù†Ø³Ø®Ø© Ø£ØµÙ„ÙŠØ© Ù…Ù† Ø§Ù„Ù„Ø¹Ø¨Ø©** Ø¹Ø´Ø§Ù† ØªØ³ØªØ®Ø¯Ù… Ø§Ù„Ù…ÙˆØ¯ Ø¯Ù‡.
> - Ø§Ù„Ù…Ø´Ø±ÙˆØ¹ Ø¯Ù‡ **Ù…ÙÙŠÙ‡ÙˆØ´ Ø£ÙŠ Ù…Ù„ÙØ§Øª Ù„Ø¹Ø¨Ø© Ø£Ùˆ Ø£ØµÙˆÙ„ Ù…Ù…Ù„ÙˆÙƒØ© Ù„Ù„Ø´Ø±ÙƒØ©** â€” Ù…Ø¬Ø±Ø¯ ÙƒÙˆØ¯ C++ Ù…ÙØªÙˆØ­ Ø§Ù„Ù…ØµØ¯Ø± ÙÙ‚Ø·.

---

## Where to Buy the Game / ØªØ´ØªØ±ÙŠ Ø§Ù„Ù„Ø¹Ø¨Ø© Ù…Ù†ÙŠÙ†ØŸ

- **Steam:** https://store.steampowered.com/app/1262560/Need_for_Speed_Most_Wanted/
- **EA Official Website:** https://www.ea.com/games/need-for-speed/need-for-speed-most-wanted

---

## Screenshots / ØµÙˆØ± Ù…Ù† Ø§Ù„Ù…ÙˆØ¯

### Mod Menu UI (with Official Arabic UI)
![Mod Menu UI](MW2012_ModMenu/docs/Screenshots/Ui_1.png)

### Car Spawner
| Car Spawner 1 | Car Spawner 2 | Car Spawner 3 |
| :---: | :---: | :---: |
| ![Spawner 1](MW2012_ModMenu/docs/Screenshots/Spawner_1.png) | ![Spawner 2](MW2012_ModMenu/docs/Screenshots/Spawner_2.png) | ![Spawner 3](MW2012_ModMenu/docs/Screenshots/Spawner_3.png) |

### Photo Mode (Camera Menu & Final PNG Output)
| Photo Mode UI | Final PNG Result |
| :---: | :---: |
| ![Photo Mode UI](MW2012_ModMenu/docs/Screenshots/Photomode_Wuiopen.png) | ![Final Photo Mode Result](MW2012_ModMenu/docs/Screenshots/FinalPhotomoderesult.png) |

---

## English Guide

### Features
1. **Unlimited Nitrous (`F3`)**: Instantly refills nitrous to 100% with no cooldown as soon as a boost finishes, without getting stuck boosting or breaking normal cars when disabled. Note: the car must have a Nitrous upgrade unlocked/equipped in your save game to boost (you can use a maxed save game such as https://www.nexusmods.com/needforspeedmostwanted2012/mods/110?tab=description or any other save file you prefer).
2. **Car Spawner**: Searchable list of all 93 vehicle IDs from `VEHICLES/` plus custom ID input. Automatically loads each vehicle's saved custom rollout (including Nitrous and upgrades) and refreshes mods on spawn.
3. **Always Clean & Repaired (`F4`)**: Keeps your vehicle spotless and repaired automatically.
4. **Photo Mode (`F5`) & Clean Screenshot (`F9`)**: Detaches camera for 6-DOF free movement (`WASD`, `E`/`Q`, `Arrow Keys`), adjusts FOV (`15` - `120` deg), hides HUD, and saves PNG screenshots to `MW2012_Screenshots/`.
5. **FPS Camera Mode (`F7`)**: Driver-seat / hood first-person camera looking forward with adjustable Forward, Height, and Side offsets.
6. **Rainbow Paint Mode (`F6`)**: Cycles through all loaded in-game paint IDs continuously.
7. **Custom FPS Limit / Unlock (`F8` + `MW2012_ModMenu.ini`)**: Edit `MW2012_ModMenu.ini` (e.g. `TargetFPS = 70` for 70Hz, `0` = uncapped) or change it in-game. Note: physics speed in NFS MW 2012 can scale above 60 FPS.
8. **No Police (`F10`) & No Traffic (`F11`)**: Clears heat/cops and disables ambient NPC traffic.
9. **No Crash Cam (`F12`)**: Prevents crash camera on wall/car impacts.
10. **Time of Day Changer & Lock**: Change lighting from day to night (with Dawn, Noon, Sunset, Night presets or custom hour slider) and optionally lock the time of day.
11. **Official Arabic UI Unlocker (`[Language] EnableArabic=1`)**: Unlocks the hidden official Arabic translation, RTL layout, and Arabic font (`1170003.BNDL`) built into the PC game without modifying any `.BNDL` files or Windows Registry keys. Toggle it under **World -> Game Language** (requires game restart) or set `EnableArabic=1` in `MW2012_ModMenu.ini`. (A standalone `version.dll` version is also available in `MW2012_ArabicEnabler/` if you want Arabic without the mod menu.)
12. **SEH Crash Guard**: Catches exceptions in mod features so the game does not crash during loading screens.

> [!NOTE]
> **Why No-Clip was removed:** True vehicle No-Clip in NFS: Most Wanted (2012) conflicts with the engine's physics/teleport state and causes crashes when toggled. **Photo Mode (`F5`)** already works as a reliable mini no-clip / free-roam camera to explore anywhere on the map without crashing.

> [!WARNING]
> **FPS / V-Sync & Physics:** Disabling V-Sync or raising the FPS limit above 60 affects the game's physics â€” even 61 FPS changes physics timing slightly. Around 60â€“70 FPS can still be playable, but above 70â€“80 FPS the car becomes very hard to control. Rewriting/reverse-engineering the engine to decouple physics from high FPS is not feasible.
>
> **Startup Settings:** The mod intentionally does **not** auto-enable gameplay toggles on startup because activating them before the game finishes loading into your car will crash the game. Always wait until you are loaded into your car before enabling features. Auto-enable on load may be looked into in a future update, though it requires significant work and ongoing maintenance is not guaranteed.

### Installation & Usage
1. Copy `dinput8.dll` into your game folder next to `NFS13.exe`.
2. Launch the game. Press **`Insert`** or **`F1`** to open/close the mod menu.
3. Optional: Edit `MW2012_ModMenu.ini` next to `NFS13.exe` to set your preferred `TargetFPS` (e.g. `70`).

### Build from Source (Windows, MSVC x86 + CMake)
```powershell
cmake -S MW2012_ModMenu -B MW2012_ModMenu/build -A Win32
cmake --build MW2012_ModMenu/build --config Release
```

### Customizing the Mod & Game Settings Help
- **Modify or Extend This Mod Yourself:** Since I may move on to bigger and more important projects, ongoing updates are not guaranteed. If you own a **legitimate copy** of the game, you are welcome to use this open-source code with AI coding assistants such as **Antigravity by Google**, **Codex by ChatGPT**, **Claude**, or **DeepSeek** to add, remove, edit, or enhance features however you like.
- **Controls, Keybinds & Save Files:** If you struggle with anything in the game such as changing controls or keybinds (since game settings are stored with the save file), you can ask **Gemini**, **ChatGPT**, or another AI assistant how to adjust them. You can use the maxed save file linked above (https://www.nexusmods.com/needforspeedmostwanted2012/mods/110?tab=description) or any other save file you prefer.

---

## Ø§Ù„Ø¯Ù„ÙŠÙ„ Ø¨Ø§Ù„Ø¹Ø±Ø¨ÙŠ (Ø§Ù„Ù…ØµØ±ÙŠ)

### Ø§Ù„Ù…Ù…ÙŠØ²Ø§Øª
1. **Ù†ÙŠØªØ±Ùˆ Ù„Ø§ Ù†Ù‡Ø§Ø¦ÙŠ (`F3`)**: Ø¨ÙŠÙÙˆÙ‘Ù„ Ø§Ù„Ù†ÙŠØªØ±Ùˆ Ù„Ù€ 100% ÙÙˆØ±Ø§Ù‹ Ù…Ù† ØºÙŠØ± Ø£ÙŠ Cooldown Ø£ÙˆÙ„ Ù…Ø§ Ø§Ù„Ø¶ØºØ·Ø© ØªØ®Ù„ØµØŒ Ù…Ù† ØºÙŠØ± Ù…Ø§ ÙŠØ¹Ù„Ù‚ Ø´ØºØ§Ù„ Ø¹Ù„Ù‰ Ø·ÙˆÙ„ Ø£Ùˆ ÙŠØ¨ÙˆÙ‘Ø¸ Ø§Ù„Ø¹Ø±Ø¨ÙŠØ§Øª Ø§Ù„Ø¹Ø§Ø¯ÙŠØ© Ù„Ùˆ Ù‚ÙÙ„ØªÙ‡. Ù…Ù„Ø­ÙˆØ¸Ø©: Ù„Ø§Ø²Ù… Ø§Ù„Ø¹Ø±Ø¨ÙŠØ© ÙŠÙƒÙˆÙ† Ù…ÙØªÙˆØ­ ÙˆÙ…Ø±ÙƒØ¨ ÙÙŠÙ‡Ø§ ØªØ±Ù‚ÙŠØ© Ø§Ù„Ù†ÙŠØªØ±Ùˆ ÙÙŠ Ø§Ù„Ù€ Save Ø¨ØªØ§Ø¹Ùƒ Ø¹Ø´Ø§Ù† ØªØ´ØªØºÙ„ (ØªÙ‚Ø¯Ø± ØªØ­Ù…Ù„ Save Ù…ÙØªÙˆØ­ ÙÙŠÙ‡ ÙƒÙ„ Ø§Ù„Ø¹Ø±Ø¨ÙŠØ§Øª ÙˆØ§Ù„ØªØ±Ù‚ÙŠØ§Øª Ù…Ù† Ù‡Ù†Ø§: https://www.nexusmods.com/needforspeedmostwanted2012/mods/110?tab=description Ø£Ùˆ ØªØ³ØªØ®Ø¯Ù… Ø£ÙŠ Save ØªØ§Ù†ÙŠ ÙŠØ¹Ø¬Ø¨Ùƒ).
2. **ØªØºÙŠÙŠØ± Ø§Ù„Ø¹Ø±Ø¨ÙŠØ§Øª Car Spawner**: Ù‚Ø§Ø¦Ù…Ø© Ø¨ÙƒÙ„ Ø§Ù„Ù€ 93 Ø¹Ø±Ø¨ÙŠØ© Ø§Ù„Ù…ÙˆØ¬ÙˆØ¯Ø© ÙÙŠ Ø§Ù„Ù„Ø¹Ø¨Ø© Ø£Ùˆ ØªÙƒØªØ¨ Ø±Ù‚Ù… Ø§Ù„Ù€ ID Ø¨Ù†ÙØ³ÙƒØŒ ÙˆØ¨ÙŠØ­Ù…Ù‘Ù„ ØªÙ„Ù‚Ø§Ø¦ÙŠØ§Ù‹ ØªØ±Ù‚ÙŠØ§Øª ÙˆØ§Ù„Ù†ÙŠØªØ±Ùˆ Ø§Ù„Ù…Ø­ÙÙˆØ¸ÙŠÙ† Ù„Ù„Ø¹Ø±Ø¨ÙŠØ© ÙÙŠ Ø§Ù„Ù€ Save Ø¨ØªØ§Ø¹Ùƒ.
3. **Ø¹Ø±Ø¨ÙŠØ© Ù†Ø¶ÙŠÙØ© Ø¯Ø§ÙŠÙ…Ø§Ù‹ (`F4`)**: Ø¨ÙŠØµÙ„Ø­ ÙˆÙŠÙ†Ø¶Ù Ø§Ù„Ø¹Ø±Ø¨ÙŠØ© Ø£ÙˆØªÙˆÙ…Ø§ØªÙŠÙƒ.
4. **ÙˆØ¶Ø¹ Ø§Ù„ØªØµÙˆÙŠØ± Photo Mode (`F5`) ÙˆØ­ÙØ¸ Ø§Ù„ØµÙˆØ± (`F9`)**: ÙƒØ§Ù…ÙŠØ±Ø§ Ø­Ø±Ø© (`WASD`ØŒ `E`/`Q`ØŒ ÙˆØ§Ù„Ø£Ø³Ù‡Ù…)ØŒ ØªØ­ÙƒÙ… ÙÙŠ Ø§Ù„Ù€ FOVØŒ Ø¥Ø®ÙØ§Ø¡ Ø§Ù„Ù€ HUDØŒ ÙˆØ­ÙØ¸ Ø§Ù„ØµÙˆØ± Ø¨ØµÙŠØºØ© **PNG** Ø¬ÙˆÙ‡ ÙÙˆÙ„Ø¯Ø± `MW2012_Screenshots/`.
5. **ÙƒØ§Ù…ÙŠØ±Ø§ Ù…Ù†Ø¸ÙˆØ± Ø£ÙˆÙ„ FPS (`F7`)**: ÙƒØ§Ù…ÙŠØ±Ø§ Ù…Ù† Ù…ÙƒØ§Ù† Ø§Ù„Ø³ÙˆØ§Ù‚ Ù„Ù‚Ø¯Ø§Ù… Ù…Ø¹ ØªØ­ÙƒÙ… ÙÙŠ Ø§Ù„Ù…ÙƒØ§Ù†.
6. **Ø£Ù„ÙˆØ§Ù† Ù‚ÙˆØ³ Ù‚Ø²Ø­ Rainbow Paint (`F6`)**: Ø¨ÙŠØºÙŠØ± Ù„ÙˆÙ† Ø§Ù„Ø¹Ø±Ø¨ÙŠØ© Ø¨Ø´ÙƒÙ„ Ù…Ø³ØªÙ…Ø± Ù…Ù† Ø£Ù„ÙˆØ§Ù† Ø§Ù„Ù„Ø¹Ø¨Ø©.
7. **ØªØ¹Ø¯ÙŠÙ„ Ø§Ù„ÙØ±ÙŠÙ…Ø§Øª (`F8` + Ù…Ù„Ù `MW2012_ModMenu.ini`)**: ØªÙ‚Ø¯Ø± ØªØ¹Ø¯Ù„ Ù…Ù„Ù `MW2012_ModMenu.ini` ÙˆØªÙƒØªØ¨ `TargetFPS = 70` Ù„Ùˆ Ø´Ø§Ø´ØªÙƒ 70Hz (Ø£Ùˆ `0` Ù„ÙØªØ­ Ø§Ù„ÙØ±ÙŠÙ…Ø§Øª Ø¨Ø§Ù„ÙƒØ§Ù…Ù„ â€” Ø®Ø¯ Ø¨Ø§Ù„Ùƒ Ø¥Ù† Ø³Ø±Ø¹Ø© Ø§Ù„Ù„Ø¹Ø¨Ø© Ù…Ù…ÙƒÙ† ØªØ²ÙŠØ¯ ÙÙˆÙ‚ 60 ÙØ±ÙŠÙ…).
8. **Ù…Ù†Ø¹ Ø§Ù„Ø´Ø±Ø·Ø© (`F10`) ÙˆÙ…Ù†Ø¹ Ø§Ù„Ø²Ø­Ù…Ø© (`F11`)**: Ø¨ÙŠÙ…Ø³Ø­ Ø§Ù„Ø¨ÙˆÙ„ÙŠØ³ ÙˆØ§Ù„Ù€ Heat ÙˆÙŠÙˆÙ‚Ù Ø¹Ø±Ø¨ÙŠØ§Øª Ø§Ù„Ø´Ø§Ø±Ø¹.
9. **Ù…Ù†Ø¹ ÙƒØ§Ù…ÙŠØ±Ø§ Ø§Ù„Ø­ÙˆØ§Ø¯Ø« No Crash Cam (`F12`)**: Ø¨ÙŠÙ…Ù†Ø¹ ÙƒØ§Ù…ÙŠØ±Ø§ Ø§Ù„Ø®Ø¨Ø·Ø§Øª.
10. **ØªØºÙŠÙŠØ± ÙˆØªØ«Ø¨ÙŠØª Ø§Ù„ÙˆÙ‚Øª (Time of Day)**: ØªÙ‚Ø¯Ø± ØªØºÙŠØ± Ø§Ù„ÙˆÙ‚Øª Ù…Ù† Ø§Ù„ØµØ¨Ø­ Ù„Ù„ÙŠÙ„ (Ø£Ùˆ ØªØ®ØªØ§Ø± Ø§Ù„ÙØ¬Ø±/Ø§Ù„Ø¶Ù‡Ø±/Ø§Ù„ØºØ±ÙˆØ¨/Ø§Ù„Ù„ÙŠÙ„) ÙˆØªØ«Ø¨Øª Ø§Ù„ÙˆÙ‚Øª Ø§Ù„Ù„ÙŠ Ø¹Ø§ÙŠØ²Ù‡.
11. **ØªÙØ¹ÙŠÙ„ Ø§Ù„Ù„ØºØ© Ø§Ù„Ø¹Ø±Ø¨ÙŠØ© Ø§Ù„Ø±Ø³Ù…ÙŠØ© (`EnableArabic=1`)**: Ø¨ÙŠÙØ¹Ù‘Ù„ Ø§Ù„ØªØ±Ø¬Ù…Ø© Ø§Ù„Ø¹Ø±Ø¨ÙŠØ© Ø§Ù„Ø±Ø³Ù…ÙŠØ© ÙˆØ§Ù„Ø®Ø· Ø§Ù„Ø¹Ø±Ø¨ÙŠ (`1170003.BNDL`) ÙˆØ§ØªØ¬Ø§Ù‡ Ø§Ù„ÙŠÙ…ÙŠÙ† Ù„Ù„ÙŠØ³Ø§Ø± Ø§Ù„Ù…ÙˆØ¬ÙˆØ¯ÙŠÙ† Ø£ØµÙ„Ø§Ù‹ Ø¬ÙˆÙ‡ Ù…Ù„ÙØ§Øª Ø§Ù„Ù„Ø¹Ø¨Ø© Ù…Ù† ØºÙŠØ± ØªØ¹Ø¯ÙŠÙ„ Ø£ÙŠ Ù…Ù„ÙØ§Øª `.BNDL` Ø£Ùˆ Ø§Ù„Ø±ÙŠØ¬Ø³ØªØ±ÙŠ. ØªÙ‚Ø¯Ø± ØªÙØ¹Ù‘Ù„Ù‡ Ù…Ù† ØªØ¨ÙˆÙŠØ¨ **World -> Game Language** (Ø¨ÙŠØ­ØªØ§Ø¬ Ø±ÙŠØ³ØªØ§Ø±Øª Ù„Ù„Ø¹Ø¨Ø©) Ø£Ùˆ Ù…Ù† Ù…Ù„Ù `MW2012_ModMenu.ini`. (ÙˆÙ…ÙˆØ¬ÙˆØ¯ ÙƒÙ…Ø§Ù† Ù†Ø³Ø®Ø© Ù…Ø³ØªÙ‚Ù„Ø© `version.dll` Ø¬ÙˆÙ‡ ÙÙˆÙ„Ø¯Ø± `MW2012_ArabicEnabler/` Ù„Ùˆ Ø¹Ø§ÙŠØ² Ø§Ù„Ø¹Ø±Ø¨ÙŠ Ù„ÙˆØ­Ø¯Ù‡ Ù…Ù† ØºÙŠØ± Ù‚Ø§Ø¦Ù…Ø© Ø§Ù„Ù…ÙˆØ¯.)
12. **Ø­Ù…Ø§ÙŠØ© Ø¶Ø¯ Ø§Ù„ÙƒØ±Ø§Ø´**: Ù„Ùˆ Ø­ØµÙ„ Ø£ÙŠ Ø®Ø·Ø£ ÙˆÙ‚Øª Ø§Ù„ØªØ­Ù…ÙŠÙ„ØŒ Ø§Ù„Ù…ÙˆØ¯ Ø¨ÙŠÙˆÙ‚Ù Ø§Ù„Ù…ÙŠØ²Ø© Ø§Ù„Ù„ÙŠ Ø³Ø¨Ø¨Øª Ø§Ù„Ø®Ø·Ø£ Ù…Ù† ØºÙŠØ± Ù…Ø§ ÙŠÙ‚ÙÙ„ Ø§Ù„Ù„Ø¹Ø¨Ø©.

> [!NOTE]
> **Ù„ÙŠÙ‡ ØªÙ… Ø¥Ø²Ø§Ù„Ø© Ø§Ù„Ù€ No-ClipØŸ** ÙˆØ¶Ø¹ Ø§Ù„Ù€ No-Clip Ù„Ù„Ø¹Ø±Ø¨ÙŠØ© ØºÙŠØ± Ù…Ø³ØªÙ‚Ø± ÙÙŠ Ù…Ø­Ø±Ùƒ Ø§Ù„Ù„Ø¹Ø¨Ø© ÙˆØ¨ÙŠØ¹Ù…Ù„ ÙƒØ±Ø§Ø´ Ù„Ù…Ø§ ÙŠØªÙ‚ÙÙ„ØŒ ÙˆÙƒØ¯Ù‡ ÙƒØ¯Ù‡ **ÙˆØ¶Ø¹ Ø§Ù„ØªØµÙˆÙŠØ± Photo Mode (`F5`)** Ø¨ÙŠØ´ØªØºÙ„ ÙƒÙ€ mini no-clip ÙˆÙƒØ§Ù…ÙŠØ±Ø§ Ø­Ø±Ø© ØªÙ‚Ø¯Ø± ØªÙ„Ù Ø¨ÙŠÙ‡Ø§ Ø§Ù„Ø®Ø±ÙŠØ·Ø© ÙƒÙ„Ù‡Ø§ Ù…Ù† ØºÙŠØ± Ø£ÙŠ ÙƒØ±Ø§Ø´.

> [!WARNING]
> **ØªØ­Ø°ÙŠØ± Ø¨Ø®ØµÙˆØµ Ø§Ù„ÙØ±ÙŠÙ…Ø§Øª ÙˆØ§Ù„Ù€ V-Sync ÙˆØ§Ù„ÙÙŠØ²ÙŠØ§Ø¡:** Ù‚ÙÙ„ Ø§Ù„Ù€ V-Sync Ø£Ùˆ Ø±ÙØ¹ Ø§Ù„ÙØ±ÙŠÙ…Ø§Øª ÙÙˆÙ‚ 60 Ø¨ÙŠØ£Ø«Ø± Ø¹Ù„Ù‰ ÙÙŠØ²ÙŠØ§Ø¡ Ø§Ù„Ù„Ø¹Ø¨Ø© Ø­ØªÙ‰ Ù„Ùˆ Ø®Ù„ÙŠØªÙ‡Ø§ 61 Ø¨Ø¯Ù„ 60. Ù…Ù…ÙƒÙ† ØªÙƒÙˆÙ† Ù…Ù‚Ø¨ÙˆÙ„Ø© Ù„Ø­Ø¯ Ø­ÙˆØ§Ù„ÙŠ 70 ÙØ±ÙŠÙ…ØŒ Ù„ÙƒÙ† ÙÙˆÙ‚ 70â€“80 ÙØ±ÙŠÙ… Ø§Ù„ØªØ­ÙƒÙ… ÙÙŠ Ø§Ù„Ø¹Ø±Ø¨ÙŠØ© Ø¨ÙŠØ¨Ù‚Ù‰ ØµØ¹Ø¨ Ø¬Ø¯Ø§Ù‹ØŒ ÙˆÙ…Ø´ Ù…Ù…ÙƒÙ† Ø¥Ø¹Ø§Ø¯Ø© Ù‡Ù†Ø¯Ø³Ø© Ù…Ø­Ø±Ùƒ Ø§Ù„Ù„Ø¹Ø¨Ø© Ø¹Ø´Ø§Ù† ÙŠÙ‚Ø¨Ù„ ÙØ±ÙŠÙ…Ø§Øª Ø¹Ø§Ù„ÙŠØ© Ù…Ù† ØºÙŠØ± Ù…Ø´Ø§ÙƒÙ„ ÙÙŠ Ø§Ù„ÙÙŠØ²ÙŠØ§Ø¡.
>
> **ØªÙØ¹ÙŠÙ„ Ø§Ù„Ø¥Ø¹Ø¯Ø§Ø¯Ø§Øª Ø¹Ù†Ø¯ Ø§Ù„ØªØ´ØºÙŠÙ„:** Ø§Ù„Ù…ÙˆØ¯ Ù…Ø´ Ø¨ÙŠÙØ¹Ù‘Ù„ Ø§Ù„Ù…Ù…ÙŠØ²Ø§Øª Ø£ÙˆØªÙˆÙ…Ø§ØªÙŠÙƒ Ø£ÙˆÙ„ Ù…Ø§ Ø§Ù„Ù„Ø¹Ø¨Ø© ØªÙØªØ­ Ù„Ø£Ù† Ø¯Ù‡ Ø¨ÙŠØ¹Ù…Ù„ ÙƒØ±Ø§Ø´ Ù‚Ø¨Ù„ Ù…Ø§ Ø§Ù„Ø¹Ø±Ø¨ÙŠØ© ØªØ­Ù…Ù‘Ù„. Ù„Ø§Ø²Ù… ØªØ³ØªÙ†Ù‰ Ù„Ø­Ø¯ Ù…Ø§ Ø§Ù„Ù„Ø¹Ø¨Ø© ØªØ¯Ø®Ù„ ÙˆØªØ­Ù…Ù‘Ù„ Ø¹Ø±Ø¨ÙŠØªÙƒ ÙˆØ¨Ø¹Ø¯ÙŠÙ† ØªÙØ¹Ù‘Ù„ Ø§Ù„Ù„ÙŠ Ø¹Ø§ÙŠØ²Ù‡. Ù…Ù…ÙƒÙ† Ø§Ù„Ù…ÙˆØ¶ÙˆØ¹ Ø¯Ù‡ ÙŠØªØµÙ„Ø­ ÙÙŠ ØªØ­Ø¯ÙŠØ« Ù…Ø³ØªÙ‚Ø¨Ù„ÙŠØŒ Ù„ÙƒÙ† Ù‡ÙŠØ§Ø®Ø¯ ÙˆÙ‚Øª ÙƒØ¨ÙŠØ± ÙˆÙ…Ø´ Ù…Ø¶Ù…ÙˆÙ† ÙŠÙƒÙˆÙ† ÙÙŠÙ‡ ØµÙŠØ§Ù†Ø© Ù…Ø³ØªÙ…Ø±Ø©.

### Ø·Ø±ÙŠÙ‚Ø© Ø§Ù„ØªØ´ØºÙŠÙ„
1. Ø§Ù†Ø³Ø® Ù…Ù„Ù `dinput8.dll` ÙˆØ­Ø·Ù‡ ÙÙŠ ÙÙˆÙ„Ø¯Ø± Ø§Ù„Ù„Ø¹Ø¨Ø© Ø¬Ù†Ø¨ `NFS13.exe`.
2. Ø§ÙØªØ­ Ø§Ù„Ù„Ø¹Ø¨Ø©ØŒ ÙˆØ¯ÙˆØ³ **`Insert`** Ø£Ùˆ **`F1`** Ø¹Ø´Ø§Ù† ØªÙØªØ­ Ø£Ùˆ ØªÙ‚ÙÙ„ Ø§Ù„Ù‚Ø§Ø¦Ù…Ø©.
3. Ù„Ùˆ Ø¹Ø§ÙŠØ² ØªØ¹Ø¯Ù„ Ø§Ù„ÙØ±ÙŠÙ…Ø§Øª (Ù…Ø«Ù„Ø§Ù‹ 70 ÙØ±ÙŠÙ…)ØŒ Ø§ÙØªØ­ Ù…Ù„Ù `MW2012_ModMenu.ini` Ø¬Ù†Ø¨ `NFS13.exe` ÙˆØºÙŠØ± `TargetFPS`.

### ØªØ¹Ø¯ÙŠÙ„ Ø§Ù„Ù…ÙˆØ¯ ÙˆÙ…Ø³Ø§Ø¹Ø¯Ø© Ø¥Ø¹Ø¯Ø§Ø¯Ø§Øª Ø§Ù„Ù„Ø¹Ø¨Ø©
- **ØªØ¹Ø¯ÙŠÙ„ ÙˆØªØ·ÙˆÙŠØ± Ø§Ù„Ù…ÙˆØ¯ Ø¨Ù†ÙØ³Ùƒ:** Ø¹Ø´Ø§Ù† Ù…Ù…ÙƒÙ† Ø£ØªÙ†Ù‚Ù„ Ù„Ù…Ø´Ø§Ø±ÙŠØ¹ Ø£ÙƒØ¨Ø± ÙˆØ£Ù‡Ù…ØŒ Ø§Ù„ØªØ­Ø¯ÙŠØ«Ø§Øª Ø§Ù„Ù…Ø³ØªÙ…Ø±Ø© Ù…Ø´ Ù…Ø¶Ù…ÙˆÙ†Ø©. Ù„Ùˆ Ø¹Ù†Ø¯Ùƒ **Ù†Ø³Ø®Ø© Ø£ØµÙ„ÙŠØ© Ù…Ù† Ø§Ù„Ù„Ø¹Ø¨Ø©**ØŒ ØªÙ‚Ø¯Ø± ØªØ³ØªØ®Ø¯Ù… Ø§Ù„ÙƒÙˆØ¯ Ø§Ù„Ù…ÙØªÙˆØ­ Ø¯Ù‡ Ù…Ø¹ Ø£Ø¯ÙˆØ§Øª Ø§Ù„Ø°ÙƒØ§Ø¡ Ø§Ù„Ø§ØµØ·Ù†Ø§Ø¹ÙŠ Ø²ÙŠ **Antigravity by Google** Ø£Ùˆ **Codex by ChatGPT** Ø£Ùˆ **Claude** Ø£Ùˆ **DeepSeek** Ø¹Ø´Ø§Ù† ØªØ¶ÙŠÙ Ø£Ùˆ ØªØ´ÙŠÙ„ Ø£Ùˆ ØªØ¹Ø¯Ù„ Ø£Ùˆ ØªØ·ÙˆÙ‘Ø± Ø£ÙŠ Ù…ÙŠØ²Ø© Ø¨Ø±Ø§Ø­ØªÙƒ.
- **Ø§Ù„ØªØ­ÙƒÙ… ÙˆØ§Ù„Ø£Ø²Ø±Ø§Ø± ÙˆÙ…Ù„ÙØ§Øª Ø§Ù„Ù€ Save:** Ù„Ùˆ ÙˆØ§Ø¬Ù‡Øª Ø£ÙŠ ØµØ¹ÙˆØ¨Ø© ÙÙŠ Ø¥Ø¹Ø¯Ø§Ø¯Ø§Øª Ø§Ù„Ù„Ø¹Ø¨Ø© Ø²ÙŠ ØªØºÙŠÙŠØ± Ø£Ø²Ø±Ø§Ø± Ø§Ù„ØªØ­ÙƒÙ… (Ù„Ø£Ù† Ø¥Ø¹Ø¯Ø§Ø¯Ø§Øª Ø§Ù„Ù„Ø¹Ø¨Ø© Ø¨ØªØªØºÙŠØ± Ù…Ø¹ Ù…Ù„Ù Ø§Ù„Ù€ Save)ØŒ ØªÙ‚Ø¯Ø± ØªØ³Ø£Ù„ **Gemini** Ø£Ùˆ **ChatGPT** Ø¥Ø²Ø§ÙŠ ØªØ¹Ø¯Ù„Ù‡Ø§. ÙˆØªÙ‚Ø¯Ø± ØªØ³ØªØ®Ø¯Ù… Ø±Ø§Ø¨Ø· Ø§Ù„Ù€ Save Ø§Ù„Ù…ÙˆØ¬ÙˆØ¯ ÙÙˆÙ‚ (https://www.nexusmods.com/needforspeedmostwanted2012/mods/110?tab=description) Ø£Ùˆ Ø£ÙŠ Save ØªØ§Ù†ÙŠ ÙŠØ¹Ø¬Ø¨Ùƒ.
