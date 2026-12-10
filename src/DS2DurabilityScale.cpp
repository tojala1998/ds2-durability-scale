// DS2DurabilityScale: scales (or removes) durability loss in Dark Souls II: Scholar of the First Sin (x64).
//
// Drop DS2DurabilityScale.dll and DS2DurabilityScale.ini into the game's dllMods folder.
// The function signatures and the inline-hook approach come from zofrea1's MIT-licensed
// DS2-FPS-Unlock project (https://github.com/zofrea1/DS2-FPS-Unlock-Vanilla-Scholar):
//   Copyright (c) 2026 zofrea1 (MIT License)
// This is a separate, small DLL; it does not modify that project's files.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <atomic>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "default_ini.h"

namespace {

// ---- signatures (from patches.cpp of the project above) ----
const uint8_t kDurWeapon[] = {
    0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C, 0x24, 0x18, 0x56, 0x57, 0x41, 0x56, 0x48, 0x83,
    0xEC, 0x70};
const uint8_t kDurArmor[] = {
    0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C, 0x24, 0x18, 0x48, 0x89, 0x74, 0x24, 0x20, 0x57,
    0x48, 0x83, 0xEC, 0x70, 0x48, 0x8B, 0xF1, 0x48, 0x8B, 0x49, 0x08, 0x44, 0x0F, 0x29, 0x44, 0x24,
    0x40, 0x48, 0x8B, 0x01, 0x41, 0x0F, 0xB6, 0xE9, 0x44, 0x0F, 0x28, 0xC2, 0x8B, 0xFA, 0xFF, 0x90,
    0x20, 0x01, 0x00, 0x00, 0x48, 0x85, 0xC0, 0x74, 0x0F, 0x4C, 0x8B, 0x00, 0x48, 0x8B, 0xC8, 0x41,
    0xFF, 0x50, 0x70, 0x48, 0x8B, 0xD8, 0xEB, 0x02, 0x33, 0xDB, 0x48, 0x8B, 0x46, 0x08, 0x40, 0x32,
    0xF6, 0x48, 0x89, 0x5C, 0x24, 0x30, 0x48, 0x89, 0x44, 0x24, 0x28, 0x48, 0x85, 0xDB, 0x0F, 0x84,
    0xB2, 0x00, 0x00, 0x00, 0x44, 0x0F, 0xB6, 0xC5};
const uint8_t kDurRing[] = {
    0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C, 0x24, 0x18, 0x48, 0x89, 0x74, 0x24, 0x20, 0x57,
    0x48, 0x83, 0xEC, 0x70, 0x48, 0x8B, 0xF1, 0x48, 0x8B, 0x49, 0x08, 0x44, 0x0F, 0x29, 0x44, 0x24,
    0x40, 0x48, 0x8B, 0x01, 0x41, 0x0F, 0xB6, 0xE9, 0x44, 0x0F, 0x28, 0xC2, 0x8B, 0xFA, 0xFF, 0x90,
    0x20, 0x01, 0x00, 0x00, 0x48, 0x85, 0xC0, 0x74, 0x0F, 0x4C, 0x8B, 0x00, 0x48, 0x8B, 0xC8, 0x41,
    0xFF, 0x50, 0x70, 0x48, 0x8B, 0xD8, 0xEB, 0x02, 0x33, 0xDB, 0x48, 0x8B, 0x46, 0x08, 0x40, 0x32,
    0xF6, 0x48, 0x89, 0x5C, 0x24, 0x30, 0x48, 0x89, 0x44, 0x24, 0x28, 0x48, 0x85, 0xDB, 0x0F, 0x84,
    0xB3, 0x00, 0x00, 0x00, 0x8B, 0xD7, 0x48, 0x8B};
const uint8_t kDurRingHit[] = {
    0x48, 0x89, 0x5C, 0x24, 0x10, 0x55, 0x56, 0x57, 0x48, 0x83, 0xEC, 0x60, 0x48, 0x8B, 0x05, 0xFD,
    0xBE, 0x41, 0x01, 0x48, 0x8B, 0xF1, 0x0F, 0x29};

// ---- settings ----
struct Settings {
    float scale = 0.0f;       // multiplier applied to durability LOSS. 0 = none, 0.01 = 100x durability.
    // Per-type multipliers (WeaponScale / ArmorScale / RingScale). A type whose scale is exactly 1 is left alone.
    float scale_w = 0.0f, scale_a = 0.0f, scale_r = 0.0f;
    bool weapons = true;      // derived: scale_w != 1
    bool armor = true;        // derived: scale_a != 1
    bool rings = true;        // derived: scale_r != 1
    int sign = 0;             // 0 = scale only negative deltas (loss), 1 = only positive, 2 = both
    int log_samples = 40;     // log the first N hook calls so the sign convention can be verified
};
Settings g_set;
HMODULE g_self = nullptr;
std::string g_dir;
std::atomic<int> g_samples{0};
bool g_log_miss = false;

void logf(const char* fmt, ...) {
    std::string path = g_dir + "DS2DurabilityScale.log";
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "a") != 0 || !f) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    fprintf(f, "[%04d-%02d-%02d %02d:%02d:%02d] ", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fputc('\n', f);
    fclose(f);
}

// If there is no ini next to the DLL, write the default one so it can be edited later.
// CREATE_NEW means an existing ini is never touched or overwritten.
void ensure_default_ini(const std::string& ini) {
    HANDLE h = CreateFileA(ini.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;  // already exists (the normal case) or folder not writable
    // The raw string uses \n; write it with Windows line endings so Notepad shows it properly.
    std::string text;
    for (const char* p = kDefaultIni; *p; ++p) {
        if (*p == '\n') text += '\r';
        text += *p;
    }
    DWORD written = 0;
    WriteFile(h, text.data(), static_cast<DWORD>(text.size()), &written, nullptr);
    CloseHandle(h);
}
void load_settings() {
    char path[MAX_PATH]{};
    GetModuleFileNameA(g_self, path, MAX_PATH);
    std::string p = path;
    size_t slash = p.find_last_of("\\/");
    g_dir = p.substr(0, slash + 1);
    const std::string ini = g_dir + "DS2DurabilityScale.ini";
    ensure_default_ini(ini);
    char buf[64]{};
    GetPrivateProfileStringA("Durability", "Scale", "0", buf, sizeof(buf), ini.c_str());
    g_set.scale = static_cast<float>(atof(buf));
    if (g_set.scale < 0.0f) g_set.scale = 0.0f;
    // Per-type scale. If the new key is missing (a 1.0.0 ini), fall back to the old behaviour:
    // the shared Scale, or vanilla (1) when that type's old on/off switch was 0.
    auto per_type = [&](const char* key, const char* old_toggle) -> float {
        char b[64]{};
        GetPrivateProfileStringA("Durability", key, "", b, sizeof(b), ini.c_str());
        float v;
        if (b[0]) v = static_cast<float>(atof(b));
        else if (GetPrivateProfileIntA("Durability", old_toggle, 1, ini.c_str()) == 0) v = 1.0f;
        else v = g_set.scale;
        return v < 0.0f ? 0.0f : v;
    };
    g_set.scale_w = per_type("WeaponScale", "Weapons");
    g_set.scale_a = per_type("ArmorScale", "Armor");
    g_set.scale_r = per_type("RingScale", "Rings");
    g_set.weapons = g_set.scale_w != 1.0f;
    g_set.armor = g_set.scale_a != 1.0f;
    g_set.rings = g_set.scale_r != 1.0f;
    g_set.sign = GetPrivateProfileIntA("Durability", "SignMode", 0, ini.c_str());
    g_set.log_samples = GetPrivateProfileIntA("Durability", "LogSamples", 40, ini.c_str());
}

// ---- tiny inline hook: 5 stolen bytes, near gateway page ----
struct Hook {
    uint8_t* target = nullptr;
    uint8_t* trampoline = nullptr;
    uint8_t original[5]{};
    bool installed = false;
};

void write_abs_jmp(uint8_t* at, const void* dest) {
    at[0] = 0xFF; at[1] = 0x25; at[2] = at[3] = at[4] = at[5] = 0;
    const uint64_t a = reinterpret_cast<uint64_t>(dest);
    memcpy(at + 6, &a, 8);
}

uint8_t* alloc_near(void* near_addr, size_t size) {
    SYSTEM_INFO si{};
    GetSystemInfo(&si);
    const uintptr_t gran = si.dwAllocationGranularity ? si.dwAllocationGranularity : 0x10000;
    const uintptr_t origin = reinterpret_cast<uintptr_t>(near_addr) & ~(gran - 1);
    for (uintptr_t dist = gran; dist < 0x70000000; dist += gran) {
        const uintptr_t cands[2] = {dist < origin ? origin - dist : 0, origin + dist};
        for (uintptr_t c : cands) {
            if (c < 0x10000) continue;
            void* p = VirtualAlloc(reinterpret_cast<void*>(c), size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
            if (!p) continue;
            const intptr_t rel = reinterpret_cast<intptr_t>(p) - (reinterpret_cast<intptr_t>(near_addr) + 5);
            if (rel >= INT32_MIN && rel <= INT32_MAX) return static_cast<uint8_t*>(p);
            VirtualFree(p, 0, MEM_RELEASE);
        }
    }
    return nullptr;
}

bool install_hook(Hook& h, uint8_t* site, void* detour) {
    uint8_t* block = alloc_near(site, 64);
    if (!block) return false;
    uint8_t* gateway = block;        // 14 bytes
    uint8_t* tramp = block + 16;     // 5 stolen + 14
    write_abs_jmp(gateway, detour);
    memcpy(tramp, site, 5);
    write_abs_jmp(tramp + 5, site + 5);
    DWORD old = 0;
    if (!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    memcpy(h.original, site, 5);
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<intptr_t>(gateway) - (reinterpret_cast<intptr_t>(site) + 5));
    site[0] = 0xE9;
    memcpy(site + 1, &rel, 4);
    VirtualProtect(site, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), site, 5);
    FlushInstructionCache(GetCurrentProcess(), block, 64);
    h.target = site;
    h.trampoline = tramp;
    h.installed = true;
    return true;
}

// ---- pattern scan over the exe's executable sections ----
uint8_t* find_pat(const uint8_t* pat, size_t n, int& hits) {
    auto base = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
    auto dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    auto sec = IMAGE_FIRST_SECTION(nt);
    uint8_t* found = nullptr;
    hits = 0;
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++sec) {
        if (!(sec->Characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
        uint8_t* s = base + sec->VirtualAddress;
        const size_t sz = sec->Misc.VirtualSize;
        if (sz < n) continue;
        MEMORY_BASIC_INFORMATION mbi{};
        if (!VirtualQuery(s, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT) continue;
        for (size_t k = 0; k + n <= sz; ++k) {
            if (s[k] == pat[0] && memcmp(s + k, pat, n) == 0) {
                ++hits;
                found = s + k;
            }
        }
    }
    return hits == 1 ? found : nullptr;
}

uint8_t* find_unique(const uint8_t* pat, size_t n, const char* name) {
    int hits = 0;
    uint8_t* found = find_pat(pat, n, hits);
    if (!found && g_log_miss) logf("%s: pattern matched %d times", name, hits);
    return found;
}

// If another mod has already replaced the first 5 bytes of this function with a jump (E9), returns the
// function's address. We match everything AFTER those 5 bytes, then check for the jump in front of it.
uint8_t* site_patched_by_other_mod(const uint8_t* pat, size_t n) {
    int hits = 0;
    uint8_t* tail = find_pat(pat + 5, n - 5, hits);
    return (tail && tail[-5] == 0xE9) ? tail - 5 : nullptr;
}

// Chains in FRONT of another mod's hook. The function starts with the other mod's `E9 rel32`; we put our own
// jump there and make our trampoline continue into the other mod's detour, so both effects apply
// (this mod scales the loss, then the other mod does its own adjustment).
bool install_hook_over_jmp(Hook& h, uint8_t* site, void* detour, uint8_t** their_detour) {
    int32_t old_rel = 0;
    memcpy(&old_rel, site + 1, 4);
    uint8_t* theirs = site + 5 + old_rel;
    uint8_t* block = alloc_near(site, 64);
    if (!block) return false;
    uint8_t* gateway = block;        // 14 bytes: jump to our detour
    uint8_t* tramp = block + 16;     // 14 bytes: jump to the other mod's detour
    write_abs_jmp(gateway, detour);
    write_abs_jmp(tramp, theirs);
    DWORD old = 0;
    if (!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    memcpy(h.original, site, 5);
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<intptr_t>(gateway) - (reinterpret_cast<intptr_t>(site) + 5));
    site[0] = 0xE9;
    memcpy(site + 1, &rel, 4);
    VirtualProtect(site, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), site, 5);
    FlushInstructionCache(GetCurrentProcess(), block, 64);
    h.target = site;
    h.trampoline = tramp;
    h.installed = true;
    if (their_detour) *their_detour = theirs;
    return true;
}

// ---- detours ----
using DurFn = bool(__fastcall*)(void* self, int slot, float damage, unsigned char flag);
Hook g_weapon, g_armor, g_ring, g_ringhit;

inline float adjust(const char* tag, float d, bool always, float scale) {
    float out = d;
    if (always) {
        out = d * scale;
    } else if ((g_set.sign == 0 && d < 0.0f) || (g_set.sign == 1 && d > 0.0f) || g_set.sign == 2) {
        out = d * scale;
    }
    if (g_samples.load(std::memory_order_relaxed) < g_set.log_samples && d != 0.0f) {
        if (g_samples.fetch_add(1) < g_set.log_samples) {
            logf("sample %s delta=%g -> %g", tag, d, out);
        }
    }
    return out;
}

bool __fastcall hk_weapon(void* self, int slot, float damage, unsigned char flag) {
    return reinterpret_cast<DurFn>(g_weapon.trampoline)(self, slot, adjust("weapon", damage, false, g_set.scale_w), flag);
}
bool __fastcall hk_armor(void* self, int slot, float damage, unsigned char flag) {
    return reinterpret_cast<DurFn>(g_armor.trampoline)(self, slot, adjust("armor", damage, false, g_set.scale_a), flag);
}
bool __fastcall hk_ring(void* self, int slot, float damage, unsigned char flag) {
    return reinterpret_cast<DurFn>(g_ring.trampoline)(self, slot, adjust("ring", damage, false, g_set.scale_r), flag);
}
// Ring on-hit entry: xmm2 is a hit factor multiplied into the loss (not a final signed delta).
bool __fastcall hk_ringhit(void* self, int slot, float damage, unsigned char flag) {
    return reinterpret_cast<DurFn>(g_ringhit.trampoline)(self, slot, adjust("ringhit", damage, true, g_set.scale_r), flag);
}

DWORD WINAPI worker(LPVOID) {
    load_settings();
    logf("DS2DurabilityScale starting. WeaponScale=%g ArmorScale=%g RingScale=%g (a type at exactly 1 is left alone) "
         "SignMode=%d", g_set.scale_w, g_set.scale_a, g_set.scale_r, g_set.sign);

    // Each function is either found untouched (w/a/r/rh) or already patched by another mod, e.g. DS2-FPS-Unlock's
    // DurabilityFix (w2/a2/r2/rh2: the function's address, which starts with that mod's jump).
    struct Target { const char* name; const uint8_t* sig; size_t n; bool want; uint8_t* clean; uint8_t* other; Hook* hook; void* detour; };
    Target targets[4] = {
        {"weapon", kDurWeapon, sizeof(kDurWeapon), g_set.weapons, nullptr, nullptr, &g_weapon, reinterpret_cast<void*>(&hk_weapon)},
        {"armor", kDurArmor, sizeof(kDurArmor), g_set.armor, nullptr, nullptr, &g_armor, reinterpret_cast<void*>(&hk_armor)},
        {"ring", kDurRing, sizeof(kDurRing), g_set.rings, nullptr, nullptr, &g_ring, reinterpret_cast<void*>(&hk_ring)},
        {"ring on-hit", kDurRingHit, sizeof(kDurRingHit), g_set.rings, nullptr, nullptr, &g_ringhit, reinterpret_cast<void*>(&hk_ringhit)},
    };

    // Wait for the game's code to be readable and the signatures to be present.
    for (int attempt = 0; attempt < 240; ++attempt) {
        g_log_miss = (attempt == 239);
        bool all = true;
        for (auto& t : targets) {
            if (!t.want || t.clean || t.other) continue;
            t.clean = find_unique(t.sig, t.n, t.name);
            if (!t.clean) t.other = site_patched_by_other_mod(t.sig, t.n);
            if (!t.clean && !t.other) all = false;
        }
        if (all) break;
        if (attempt == 239) {
            logf("gave up: some patterns were not found (wrong game version?). If you're using "
                 "DS2-FPS-Unlock by zofrea1 you must turn off its DurabilityFix setting.");
            // still install what we did find
        }
        Sleep(500);
    }

    bool chained = false, failed_chain = false;
    for (auto& t : targets) {
        if (t.clean) {
            if (install_hook(*t.hook, t.clean, t.detour)) logf("%s hook installed at %p", t.name, t.clean);
        } else if (t.other) {
            uint8_t* theirs = nullptr;
            if (install_hook_over_jmp(*t.hook, t.other, t.detour, &theirs)) {
                logf("%s hook installed at %p, chained in front of another mod's hook (its code is at %p)", t.name, t.other, theirs);
                chained = true;
            } else {
                failed_chain = true;
            }
        }
    }
    if (chained && !failed_chain) {
        logf("NOTE: another mod had already hooked the durability functions (almost certainly DS2-FPS-Unlock's "
             "DurabilityFix). This mod was chained in front of it, so both apply: the loss is scaled here first, then "
             "by the other mod's frame-rate correction. If durability does not behave as expected, set "
             "DurabilityFix = false in every DS2-FPS-Unlock*.ini in the Game folder and restart.");
    }
    if (failed_chain) {
        logf("CONFLICT: another mod has already patched the durability functions and this mod could not chain "
             "onto it. If you're using DS2-FPS-Unlock by zofrea1 you must turn off its DurabilityFix setting: "
             "set DurabilityFix = false in every DS2-FPS-Unlock*.ini in the Game folder, then restart the game.");
    }
    return 0;
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE mod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_self = mod;
        DisableThreadLibraryCalls(mod);
        HANDLE t = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr);
        if (t) CloseHandle(t);
    }
    return TRUE;
}
