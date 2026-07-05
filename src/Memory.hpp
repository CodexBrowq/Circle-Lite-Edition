#pragma once
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <optional>
#include <vector>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#endif

namespace circle::memory {

struct ModuleInfo {
    uintptr_t base = 0;
    size_t    size = 0;
};

struct Pattern {
    std::vector<uint8_t> bytes;
    std::string          mask;  // 'x' = match, '?' = wildcard byte

    size_t length() const { return bytes.size(); }

    static Pattern fromHex(const char* hexPattern) {
        Pattern p;

        while (*hexPattern) {
            while (*hexPattern == ' ') ++hexPattern;
            if (!*hexPattern) break;

            if (*hexPattern == '?' && *(hexPattern + 1) == '?') {
                p.bytes.push_back(0x00);
                p.mask.push_back('?');
                hexPattern += 2;
            } else if (std::isxdigit(static_cast<unsigned char>(*hexPattern)) &&
                       std::isxdigit(static_cast<unsigned char>(*(hexPattern + 1)))) {
                char hex[3] = { *hexPattern, *(hexPattern + 1), '\0' };
                p.bytes.push_back(static_cast<uint8_t>(std::strtoul(hex, nullptr, 16)));
                p.mask.push_back('x');
                hexPattern += 2;
            } else {
                ++hexPattern;
            }
        }

        return p;
    }
};

inline std::optional<ModuleInfo> findModule(const char* name) {
#ifdef _WIN32
    HANDLE process = GetCurrentProcess();
    HMODULE modules[256];
    DWORD needed;

    if (!EnumProcessModules(process, modules, sizeof(modules), &needed))
        return std::nullopt;

    DWORD count = needed / sizeof(HMODULE);
    char lowerName[260];
    size_t nameLen = std::strlen(name);
    for (size_t i = 0; i < nameLen; ++i)
        lowerName[i] = static_cast<char>(std::tolower(name[i]));
    lowerName[nameLen] = '\0';

    for (DWORD i = 0; i < count; ++i) {
        char modName[MAX_PATH];
        if (!GetModuleBaseNameA(process, modules[i], modName, MAX_PATH))
            continue;

        char lower[260];
        size_t ml = std::strlen(modName);
        for (size_t j = 0; j < ml; ++j)
            lower[j] = static_cast<char>(std::tolower(modName[j]));
        lower[ml] = '\0';

        if (std::strstr(lower, lowerName)) {
            MODULEINFO info;
            if (GetModuleInformation(process, modules[i], &info, sizeof(info))) {
                return ModuleInfo{
                    reinterpret_cast<uintptr_t>(info.lpBaseOfDll),
                    info.SizeOfImage
                };
            }
        }
    }
#else
    HMODULE h = GetModuleHandleA(name);
    if (h) {
        return ModuleInfo{ reinterpret_cast<uintptr_t>(h), 0x800000 };
    }
#endif
    return std::nullopt;
}

inline std::optional<uintptr_t> scanPattern(const Pattern& pattern,
                                             uintptr_t start, size_t size) {
    if (pattern.length() == 0 || size == 0) return std::nullopt;

    const auto* code = reinterpret_cast<const uint8_t*>(start);

    for (size_t i = 0; i < size - pattern.length() + 1; ++i) {
        bool found = true;
        for (size_t j = 0; j < pattern.length(); ++j) {
            if (pattern.mask[j] == 'x' &&
                code[i + j] != pattern.bytes[j]) {
                found = false;
                break;
            }
        }
        if (found)
            return start + i;
    }

    return std::nullopt;
}

inline std::optional<uintptr_t> findGdBase() {
    const char* candidates[] = {
        "libcocos2d.dll",
        "GeometryDash.exe",
        "GeometryDash",
        nullptr
    };

    for (int i = 0; candidates[i]; ++i) {
        auto mod = findModule(candidates[i]);
        if (mod.has_value())
            return mod->base;
    }

    return std::nullopt;
}

} // namespace circle::memory
