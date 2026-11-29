#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

namespace {

HMODULE g_realVersion = nullptr;
FARPROC g_procs[17]{};
int     g_logLines    = 0;

using FnCreateFileA        = HANDLE(WINAPI*)(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
using FnGetFileAttributesA = DWORD(WINAPI*)(LPCSTR);

FnCreateFileA        g_origCreateFileA        = nullptr;
FnGetFileAttributesA g_origGetFileAttributesA = nullptr;

constexpr const char* kExportNames[17] = {
    "GetFileVersionInfoA",
    "GetFileVersionInfoByHandle",
    "GetFileVersionInfoExA",
    "GetFileVersionInfoExW",
    "GetFileVersionInfoSizeA",
    "GetFileVersionInfoSizeExA",
    "GetFileVersionInfoSizeExW",
    "GetFileVersionInfoSizeW",
    "GetFileVersionInfoW",
    "VerFindFileA",
    "VerFindFileW",
    "VerInstallFileA",
    "VerInstallFileW",
    "VerLanguageNameA",
    "VerLanguageNameW",
    "VerQueryValueA",
    "VerQueryValueW",
};

void LoadRealVersionDll() {
    if (g_realVersion) return;
    char sysDir[MAX_PATH]{};
    if (GetSystemDirectoryA(sysDir, MAX_PATH) == 0) return;
    char path[MAX_PATH]{};
    std::snprintf(path, sizeof(path), "%s\\version.dll", sysDir);
    g_realVersion = LoadLibraryA(path);
    if (!g_realVersion) return;
    for (int i = 0; i < 17; ++i) {
        g_procs[i] = GetProcAddress(g_realVersion, kExportNames[i]);
    }
}

bool PatchBytes(void* addr, const uint8_t* expected, size_t expectedLen, const uint8_t* patch, size_t patchLen) {
    if (!addr || !patch || patchLen == 0) return false;
    if (expected && expectedLen > 0) {
        if (std::memcmp(addr, expected, expectedLen) != 0) {
            return false;
        }
    }
    DWORD oldProt = 0;
    if (!VirtualProtect(addr, patchLen, PAGE_EXECUTE_READWRITE, &oldProt)) {
        return false;
    }
    std::memcpy(addr, patch, patchLen);
    VirtualProtect(addr, patchLen, oldProt, &oldProt);
    FlushInstructionCache(GetCurrentProcess(), addr, patchLen);
    return true;
}

void AppendLog(const char* msg) {
    if (g_logLines >= 80) return;
    g_logLines++;
    FILE* f = nullptr;
    if (fopen_s(&f, "MW2012_ArabicEnabler.log", "a") == 0 && f) {
        std::fputs(msg, f);
        std::fclose(f);
    }
}

bool TryRedirectArabicPath(const char* inPath, std::string& outPath) {
    if (!inPath) return false;
    outPath = inPath;
    auto replaceAll = [&](const char* from, const char* to) -> bool {
        bool changed = false;
        size_t pos = 0;
        size_t flen = std::strlen(from);
        size_t tlen = std::strlen(to);
        while ((pos = outPath.find(from, pos)) != std::string::npos) {
            outPath.replace(pos, flen, to);
            pos += tlen;
            changed = true;
        }
        return changed;
    };
    bool c = false;
    c |= replaceAll("AR_SA", "EN_US");
    c |= replaceAll("ar_sa", "en_us");
    c |= replaceAll("ar_SA", "en_US");
    c |= replaceAll("arSA",  "enUS");
    c |= replaceAll("\\AR\\", "\\EN_US\\");
    c |= replaceAll("/AR/",   "/EN_US/");
    c |= replaceAll("\\ar\\", "\\EN_US\\");
    c |= replaceAll("/ar/",   "/EN_US/");
    c |= replaceAll("_ar.",   "_en_US.");
    return c;
}

HANDLE WINAPI HookedCreateFileA(
    LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
    LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes, HANDLE hTemplateFile
) {
    HANDLE h = g_origCreateFileA(
        lpFileName, dwDesiredAccess, dwShareMode,
        lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile
    );
    if (h == INVALID_HANDLE_VALUE && lpFileName && dwCreationDisposition == OPEN_EXISTING) {
        std::string redir;
        if (TryRedirectArabicPath(lpFileName, redir)) {
            h = g_origCreateFileA(
                redir.c_str(), dwDesiredAccess, dwShareMode,
                lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile
            );
            if (h != INVALID_HANDLE_VALUE) {
                char buf[512]{};
                std::snprintf(buf, sizeof(buf), "[REDIR] %s -> %s\n", lpFileName, redir.c_str());
                AppendLog(buf);
                return h;
            }
        }
        char buf[512]{};
        std::snprintf(buf, sizeof(buf), "[MISS CreateFileA] %s\n", lpFileName);
        AppendLog(buf);
    }
    return h;
}

DWORD WINAPI HookedGetFileAttributesA(LPCSTR lpFileName) {
    DWORD a = g_origGetFileAttributesA(lpFileName);
    if (a == INVALID_FILE_ATTRIBUTES && lpFileName) {
        std::string redir;
        if (TryRedirectArabicPath(lpFileName, redir)) {
            DWORD a2 = g_origGetFileAttributesA(redir.c_str());
            if (a2 != INVALID_FILE_ATTRIBUTES) {
                return a2;
            }
        }
    }
    return a;
}

bool HookIat(HMODULE mod, const char* dllName, const char* funcName, void* newFunc, void** outOrig) {
    if (!mod) return false;
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(mod);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<uint8_t*>(mod) + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;

    auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress) return false;

    auto* imp = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(reinterpret_cast<uint8_t*>(mod) + dir.VirtualAddress);
    for (; imp->Name; ++imp) {
        const char* name = reinterpret_cast<const char*>(reinterpret_cast<uint8_t*>(mod) + imp->Name);
        if (_stricmp(name, dllName) != 0) continue;

        auto* origThunk = reinterpret_cast<IMAGE_THUNK_DATA*>(reinterpret_cast<uint8_t*>(mod) + imp->OriginalFirstThunk);
        auto* firstThunk = reinterpret_cast<IMAGE_THUNK_DATA*>(reinterpret_cast<uint8_t*>(mod) + imp->FirstThunk);
        for (; origThunk->u1.AddressOfData; ++origThunk, ++firstThunk) {
            if (IMAGE_SNAP_BY_ORDINAL(origThunk->u1.Ordinal)) continue;
            auto* byName = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(reinterpret_cast<uint8_t*>(mod) + origThunk->u1.AddressOfData);
            if (std::strcmp(reinterpret_cast<const char*>(byName->Name), funcName) == 0) {
                DWORD oldProt = 0;
                if (!VirtualProtect(&firstThunk->u1.Function, sizeof(void*), PAGE_READWRITE, &oldProt)) return false;
                if (outOrig) *outOrig = reinterpret_cast<void*>(firstThunk->u1.Function);
                firstThunk->u1.Function = reinterpret_cast<DWORD>(newFunc);
                VirtualProtect(&firstThunk->u1.Function, sizeof(void*), oldProt, &oldProt);
                return true;
            }
        }
    }
    return false;
}

void WriteLog(const char* msg) {
    FILE* f = nullptr;
    if (fopen_s(&f, "MW2012_ArabicEnabler.log", "w") == 0 && f) {
        std::fputs(msg, f);
        std::fclose(f);
    }
}

void ApplyArabicPatch() {
    uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
    if (!base) return;

    // NFS13.exe v1.4.0.0 verified RVAs:
    // 0x00414830 (RVA 0x00014830): GetLanguageIdFromRegistry() -> sets [base + 0xCEB8A0]
    // 0x00AC5130 (RVA 0x006C5130): GetGameLanguageId() (SKU-filtered wrapper)
    constexpr uintptr_t RVA_GET_LANG_REG = 0x00014830;
    constexpr uintptr_t RVA_GET_LANG_SKU = 0x006C5130;
    constexpr uintptr_t RVA_GLOBAL_LANG  = 0x00CEB8A0;
    constexpr uint32_t  kGameLangArabic  = 14; // 0x0E = ar_sa (UI/LANGUAGE/0014.BNDL)

    uint32_t globalLangAddr = static_cast<uint32_t>(base + RVA_GLOBAL_LANG);

    // Patch 1: GetLanguageIdFromRegistry -> mov eax, 14; mov [g_LanguageId], eax; ret
    const uint8_t exp1[3] = { 0x83, 0xEC, 0x48 };
    uint8_t patch1[11] = {
        0xB8, static_cast<uint8_t>(kGameLangArabic), 0x00, 0x00, 0x00, // mov eax, 14
        0xA3, 0x00, 0x00, 0x00, 0x00,                                  // mov [globalLangAddr], eax
        0xC3                                                           // ret
    };
    std::memcpy(&patch1[6], &globalLangAddr, 4);

    // Patch 2: GetGameLanguageId -> mov eax, 14; ret (bypasses SKU region lock)
    const uint8_t exp2[5] = { 0xE8, 0xFB, 0xF6, 0x94, 0xFF };
    const uint8_t patch2[6] = {
        0xB8, static_cast<uint8_t>(kGameLangArabic), 0x00, 0x00, 0x00, // mov eax, 14
        0xC3                                                           // ret
    };

    bool ok1 = PatchBytes(reinterpret_cast<void*>(base + RVA_GET_LANG_REG), exp1, sizeof(exp1), patch1, sizeof(patch1));
    bool ok2 = PatchBytes(reinterpret_cast<void*>(base + RVA_GET_LANG_SKU), exp2, sizeof(exp2), patch2, sizeof(patch2));

    HMODULE exeMod = GetModuleHandleA(nullptr);
    bool iat1 = HookIat(exeMod, "KERNEL32.dll", "CreateFileA",        reinterpret_cast<void*>(&HookedCreateFileA),        reinterpret_cast<void**>(&g_origCreateFileA));
    bool iat2 = HookIat(exeMod, "KERNEL32.dll", "GetFileAttributesA", reinterpret_cast<void*>(&HookedGetFileAttributesA), reinterpret_cast<void**>(&g_origGetFileAttributesA));

    char buf[384]{};
    std::snprintf(
        buf, sizeof(buf),
        "MW2012_ArabicEnabler loaded (base=0x%08X)\n"
        "Patch GetLanguageIdFromRegistry (0x%08X): %s\n"
        "Patch GetGameLanguageId         (0x%08X): %s\n"
        "IAT CreateFileA / GetFileAttr           : %s / %s\n",
        static_cast<unsigned>(base),
        static_cast<unsigned>(base + RVA_GET_LANG_REG), ok1 ? "OK" : "SKIPPED/MISMATCH",
        static_cast<unsigned>(base + RVA_GET_LANG_SKU), ok2 ? "OK" : "SKIPPED/MISMATCH",
        iat1 ? "OK" : "NO", iat2 ? "OK" : "NO"
    );
    WriteLog(buf);
}

} // namespace

#define DEFINE_PROXY(idx, name) \
    extern "C" __declspec(naked) void Proxy_##name() { \
        __asm { jmp dword ptr [g_procs + (idx * 4)] } \
    }

DEFINE_PROXY(0,  GetFileVersionInfoA)
DEFINE_PROXY(1,  GetFileVersionInfoByHandle)
DEFINE_PROXY(2,  GetFileVersionInfoExA)
DEFINE_PROXY(3,  GetFileVersionInfoExW)
DEFINE_PROXY(4,  GetFileVersionInfoSizeA)
DEFINE_PROXY(5,  GetFileVersionInfoSizeExA)
DEFINE_PROXY(6,  GetFileVersionInfoSizeExW)
DEFINE_PROXY(7,  GetFileVersionInfoSizeW)
DEFINE_PROXY(8,  GetFileVersionInfoW)
DEFINE_PROXY(9,  VerFindFileA)
DEFINE_PROXY(10, VerFindFileW)
DEFINE_PROXY(11, VerInstallFileA)
DEFINE_PROXY(12, VerInstallFileW)
DEFINE_PROXY(13, VerLanguageNameA)
DEFINE_PROXY(14, VerLanguageNameW)
DEFINE_PROXY(15, VerQueryValueA)
DEFINE_PROXY(16, VerQueryValueW)

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        LoadRealVersionDll();
        ApplyArabicPatch();
    } else if (reason == DLL_PROCESS_DETACH) {
        if (g_realVersion) {
            FreeLibrary(g_realVersion);
            g_realVersion = nullptr;
        }
    }
    return TRUE;
}
