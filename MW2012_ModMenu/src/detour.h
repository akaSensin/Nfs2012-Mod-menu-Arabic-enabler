#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>

/// Lightweight 32-bit x86 vtable slot hooker.
class VTableHook {
public:
    bool Hook(void** vtable, size_t index, void* detour, void** originalOut) {
        if (!vtable || !detour) return false;
        m_slot = &vtable[index];
        m_original = *m_slot;
        if (originalOut) *originalOut = m_original;

        DWORD oldProtect = 0;
        if (!VirtualProtect(m_slot, sizeof(void*), PAGE_READWRITE, &oldProtect)) {
            return false;
        }
        *m_slot = detour;
        VirtualProtect(m_slot, sizeof(void*), oldProtect, &oldProtect);
        FlushInstructionCache(GetCurrentProcess(), m_slot, sizeof(void*));
        m_hooked = true;
        return true;
    }

    void Unhook() {
        if (!m_hooked || !m_slot) return;
        DWORD oldProtect = 0;
        if (VirtualProtect(m_slot, sizeof(void*), PAGE_READWRITE, &oldProtect)) {
            *m_slot = m_original;
            VirtualProtect(m_slot, sizeof(void*), oldProtect, &oldProtect);
            FlushInstructionCache(GetCurrentProcess(), m_slot, sizeof(void*));
        }
        m_hooked = false;
    }

private:
    void** m_slot = nullptr;
    void*  m_original = nullptr;
    bool   m_hooked = false;
};

/// Lightweight 32-bit x86 5-byte relative JMP inline detour with executable trampoline.
class Detour32 {
public:
    bool Hook(void* target, void* detour, size_t stealBytes, void** trampolineOut) {
        if (m_hooked || !target || !detour || stealBytes < 5 || stealBytes > 32) return false;

        m_target     = static_cast<uint8_t*>(target);
        m_stealBytes = stealBytes;
        std::memcpy(m_origBytes, m_target, stealBytes);

        // Allocate trampoline as RW, write bytes, then switch to RX (avoids permanent RWX page).
        m_trampoline = static_cast<uint8_t*>(
            VirtualAlloc(nullptr, stealBytes + 5, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
        );
        if (!m_trampoline) return false;

        std::memcpy(m_trampoline, m_origBytes, stealBytes);
        uintptr_t jumpBackSrc = reinterpret_cast<uintptr_t>(m_trampoline + stealBytes);
        uintptr_t jumpBackDst = reinterpret_cast<uintptr_t>(m_target + stealBytes);
        m_trampoline[stealBytes] = 0xE9;
        *reinterpret_cast<int32_t*>(m_trampoline + stealBytes + 1) =
            static_cast<int32_t>(jumpBackDst - (jumpBackSrc + 5));

        DWORD trampOldProt = 0;
        if (!VirtualProtect(m_trampoline, stealBytes + 5, PAGE_EXECUTE_READ, &trampOldProt)) {
            VirtualFree(m_trampoline, 0, MEM_RELEASE);
            m_trampoline = nullptr;
            return false;
        }
        FlushInstructionCache(GetCurrentProcess(), m_trampoline, stealBytes + 5);

        DWORD oldProtect = 0;
        if (!VirtualProtect(m_target, stealBytes, PAGE_EXECUTE_READWRITE, &oldProtect)) {
            VirtualFree(m_trampoline, 0, MEM_RELEASE);
            m_trampoline = nullptr;
            return false;
        }

        m_target[0] = 0xE9;
        *reinterpret_cast<int32_t*>(m_target + 1) =
            static_cast<int32_t>(reinterpret_cast<uintptr_t>(detour) - (reinterpret_cast<uintptr_t>(m_target) + 5));
        for (size_t i = 5; i < stealBytes; ++i) {
            m_target[i] = 0x90; // NOP padding
        }

        VirtualProtect(m_target, stealBytes, oldProtect, &oldProtect);
        FlushInstructionCache(GetCurrentProcess(), m_target, stealBytes);

        if (trampolineOut) *trampolineOut = m_trampoline;
        m_hooked = true;
        return true;
    }

    void Unhook() {
        if (!m_hooked || !m_target) return;
        DWORD oldProtect = 0;
        if (VirtualProtect(m_target, m_stealBytes, PAGE_EXECUTE_READWRITE, &oldProtect)) {
            std::memcpy(m_target, m_origBytes, m_stealBytes);
            VirtualProtect(m_target, m_stealBytes, oldProtect, &oldProtect);
            FlushInstructionCache(GetCurrentProcess(), m_target, m_stealBytes);
        }
        if (m_trampoline) {
            VirtualFree(m_trampoline, 0, MEM_RELEASE);
            m_trampoline = nullptr;
        }
        m_hooked = false;
    }

private:
    uint8_t* m_target     = nullptr;
    uint8_t* m_trampoline = nullptr;
    size_t   m_stealBytes = 0;
    uint8_t  m_origBytes[32]{};
    bool     m_hooked = false;
};
