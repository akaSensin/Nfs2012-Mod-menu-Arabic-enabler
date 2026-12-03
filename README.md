# MW2012 Open Mod Menu (`NFS13.exe` v1.5.0.0)

**Made by sensin (`Akasensin` on GitHub)** | Open-Source MIT License

> [!CAUTION]
> **UNOFFICIAL MOD NOTICE / تنبيه هام جداً:**
> - This is an **unofficial**, community-made, **open-source (MIT)** mod menu for *Need for Speed: Most Wanted (2012)*.
> - **Single-Player Only:** This mod does **NOT** include or enable any Multiplayer (MP) functions.
> - You **must own and buy a legitimate copy** of the game to use this mod.
> - This repository contains **NO game files, NO game assets, and NO reverse-engineered proprietary assets** — only original C++ source code and Dear ImGui.
>
> - ده **مود غير رسمي** ومفتوح المصدر (رخصة MIT) للعبة *Need for Speed: Most Wanted (2012)*.
> - **للعب الفردي فقط (Single-Player):** المود **لا يضيف أو يدعم أي مميزات للمالتي بلاير (MP)**.
> - **لازم تشتري نسخة أصلية من اللعبة** عشان تستخدم المود ده.
> - المشروع ده **مفيهوش أي ملفات لعبة أو أصول مملوكة للشركة** — مجرد كود C++ مفتوح المصدر فقط.

---

## Where to Buy the Game / تشتري اللعبة منين؟

- **Steam:** https://store.steampowered.com/app/1262560/Need_for_Speed_Most_Wanted/
- **EA Official Website:** https://www.ea.com/games/need-for-speed/need-for-speed-most-wanted

---

## Screenshots / صور من المود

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
7. **Custom FPS Limit / Unlock (`F8` + `MW2012_ModMenu.ini`)**: Edit `MW2012_ModMenu.ini` (e.g. `TargetFPS = 70` for 70Hz, `0` = uncapped) or change it in-game. The mod keeps game speed, physics, traffic and audio at real-time speed at any target FPS (see the note below).
8. **No Police (`F10`) & No Traffic (`F11`)**: Clears heat/cops and disables ambient NPC traffic.
9. **No Crash Cam (`F12`)**: Prevents crash camera on wall/car impacts.
10. **Time of Day Changer & Lock**: Change lighting from day to night (with Dawn, Noon, Sunset, Night presets or custom hour slider) and optionally lock the time of day.
11. **Official Arabic UI Unlocker (`[Language] EnableArabic=1`)**: Unlocks the hidden official Arabic translation, RTL layout, and Arabic font (`1170003.BNDL`) built into the PC game without modifying any `.BNDL` files or Windows Registry keys. Toggle it under **World -> Game Language** (requires game restart) or set `EnableArabic=1` in `MW2012_ModMenu.ini`. (A standalone `version.dll` version is also available in `MW2012_ArabicEnabler/` if you want Arabic without the mod menu.)
12. **SEH Crash Guard**: Catches exceptions in mod features so the game does not crash during loading screens.

> [!NOTE]
> **Why No-Clip was removed:** True vehicle No-Clip in NFS: Most Wanted (2012) conflicts with the engine's physics/teleport state and causes crashes when toggled. **Photo Mode (`F5`)** already works as a reliable mini no-clip / free-roam camera to explore anywhere on the map without crashing.

> [!WARNING]
> **FPS Unlock & Physics:** The engine simulates in fixed 1/60 s steps and normally runs one step per rendered frame, so simply raising the FPS limit makes the whole game (car speed, traffic, audio pitch) run faster. The mod now decides how many native 1/60 s steps to run per frame from real elapsed time, so gameplay, traffic and audio stay at normal speed at any rate (60, 144, uncapped, etc.). Game logic still updates at 60 Hz; rendering, camera and HUD run at the full frame rate.
>
> **Supported game version:** Built and tested for `NFS13.exe` **v1.5.0.0**. This is the final, official patch of the game and the same build is used by every release (Steam, EA app, retail disc/CD copies, etc.), so the mod works on all of them as long as the executable is v1.5.0.0.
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

## الدليل بالعربي (المصري)

### المميزات
1. **نيترو لا نهائي (`F3`)**: بيفوّل النيترو لـ 100% فوراً من غير أي Cooldown أول ما الضغطة تخلص، من غير ما يعلق شغال على طول أو يبوّظ العربيات العادية لو قفلته. ملحوظة: لازم العربية يكون مفتوح ومركب فيها ترقية النيترو في الـ Save بتاعك عشان تشتغل (تقدر تحمل Save مفتوح فيه كل العربيات والترقيات من هنا: https://www.nexusmods.com/needforspeedmostwanted2012/mods/110?tab=description أو تستخدم أي Save تاني يعجبك).
2. **تغيير العربيات Car Spawner**: قائمة بكل الـ 93 عربية الموجودة في اللعبة أو تكتب رقم الـ ID بنفسك، وبيحمّل تلقائياً ترقيات والنيترو المحفوظين للعربية في الـ Save بتاعك.
3. **عربية نضيفة دايماً (`F4`)**: بيصلح وينضف العربية أوتوماتيك.
4. **وضع التصوير Photo Mode (`F5`) وحفظ الصور (`F9`)**: كاميرا حرة (`WASD`، `E`/`Q`، والأسهم)، تحكم في الـ FOV، إخفاء الـ HUD، وحفظ الصور بصيغة **PNG** جوه فولدر `MW2012_Screenshots/`.
5. **كاميرا منظور أول FPS (`F7`)**: كاميرا من مكان السواق لقدام مع تحكم في المكان.
6. **ألوان قوس قزح Rainbow Paint (`F6`)**: بيغير لون العربية بشكل مستمر من ألوان اللعبة.
7. **تعديل الفريمات (`F8` + ملف `MW2012_ModMenu.ini`)**: تقدر تعدل ملف `MW2012_ModMenu.ini` وتكتب `TargetFPS = 70` لو شاشتك 70Hz (أو `0` لفتح الفريمات بالكامل — خد بالك إن سرعة اللعبة ممكن تزيد فوق 60 فريم).
8. **منع الشرطة (`F10`) ومنع الزحمة (`F11`)**: بيمسح البوليس والـ Heat ويوقف عربيات الشارع.
9. **منع كاميرا الحوادث No Crash Cam (`F12`)**: بيمنع كاميرا الخبطات.
10. **تغيير وتثبيت الوقت (Time of Day)**: تقدر تغير الوقت من الصبح لليل (أو تختار الفجر/الضهر/الغروب/الليل) وتثبت الوقت اللي عايزه.
11. **تفعيل اللغة العربية الرسمية (`EnableArabic=1`)**: بيفعّل الترجمة العربية الرسمية والخط العربي (`1170003.BNDL`) واتجاه اليمين لليسار الموجودين أصلاً جوه ملفات اللعبة من غير تعديل أي ملفات `.BNDL` أو الريجستري. تقدر تفعّله من تبويب **World -> Game Language** (بيحتاج ريستارت للعبة) أو من ملف `MW2012_ModMenu.ini`. (وموجود كمان نسخة مستقلة `version.dll` جوه فولدر `MW2012_ArabicEnabler/` لو عايز العربي لوحده من غير قائمة المود.)
12. **حماية ضد الكراش**: لو حصل أي خطأ وقت التحميل، المود بيوقف الميزة اللي سببت الخطأ من غير ما يقفل اللعبة.

> [!NOTE]
> **ليه تم إزالة الـ No-Clip؟** وضع الـ No-Clip للعربية غير مستقر في محرك اللعبة وبيعمل كراش لما يتقفل، وكده كده **وضع التصوير Photo Mode (`F5`)** بيشتغل كـ mini no-clip وكاميرا حرة تقدر تلف بيها الخريطة كلها من غير أي كراش.

> [!WARNING]
> **تحذير بخصوص الفريمات والـ V-Sync والفيزياء:** قفل الـ V-Sync أو رفع الفريمات فوق 60 بيأثر على فيزياء اللعبة حتى لو خليتها 61 بدل 60. ممكن تكون مقبولة لحد حوالي 70 فريم، لكن فوق 70–80 فريم التحكم في العربية بيبقى صعب جداً، ومش ممكن إعادة هندسة محرك اللعبة عشان يقبل فريمات عالية من غير مشاكل في الفيزياء.
>
> **تفعيل الإعدادات عند التشغيل:** المود مش بيفعّل المميزات أوتوماتيك أول ما اللعبة تفتح لأن ده بيعمل كراش قبل ما العربية تحمّل. لازم تستنى لحد ما اللعبة تدخل وتحمّل عربيتك وبعدين تفعّل اللي عايزه. ممكن الموضوع ده يتصلح في تحديث مستقبلي، لكن هياخد وقت كبير ومش مضمون يكون فيه صيانة مستمرة.

### طريقة التشغيل
1. انسخ ملف `dinput8.dll` وحطه في فولدر اللعبة جنب `NFS13.exe`.
2. افتح اللعبة، ودوس **`Insert`** أو **`F1`** عشان تفتح أو تقفل القائمة.
3. لو عايز تعدل الفريمات (مثلاً 70 فريم)، افتح ملف `MW2012_ModMenu.ini` جنب `NFS13.exe` وغير `TargetFPS`.

### تعديل المود ومساعدة إعدادات اللعبة
- **تعديل وتطوير المود بنفسك:** عشان ممكن أتنقل لمشاريع أكبر وأهم، التحديثات المستمرة مش مضمونة. لو عندك **نسخة أصلية من اللعبة**، تقدر تستخدم الكود المفتوح ده مع أدوات الذكاء الاصطناعي زي **Antigravity by Google** أو **Codex by ChatGPT** أو **Claude** أو **DeepSeek** عشان تضيف أو تشيل أو تعدل أو تطوّر أي ميزة براحتك.
- **التحكم والأزرار وملفات الـ Save:** لو واجهت أي صعوبة في إعدادات اللعبة زي تغيير أزرار التحكم (لأن إعدادات اللعبة بتتغير مع ملف الـ Save)، تقدر تسأل **Gemini** أو **ChatGPT** إزاي تعدلها. وتقدر تستخدم رابط الـ Save الموجود فوق (https://www.nexusmods.com/needforspeedmostwanted2012/mods/110?tab=description) أو أي Save تاني يعجبك.
