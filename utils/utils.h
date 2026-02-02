#pragma once

template<typename t>
inline t read(uintptr_t addr)
{
    return *(t*)(addr);
}

template<typename t>
inline void write(uintptr_t addr, t value)
{
    *(t*)(addr) = value;
}

inline PIMAGE_NT_HEADERS getHeader(HMODULE module)
{
	return (PIMAGE_NT_HEADERS)((PBYTE)module + PIMAGE_DOS_HEADER(module)->e_lfanew);
}

namespace utils
{
    template<typename T = uintptr_t>
    inline T GetPatternAddress(HMODULE module, LPCSTR pattern, LPCSTR mask)
    {
        size_t size = getHeader(module)->OptionalHeader.SizeOfImage;

        auto checkMask = [](PBYTE buffer, LPCSTR pattern, LPCSTR mask) -> BOOL
        {
            for (auto x = buffer; *mask; pattern++, mask++, x++) {
                auto addr = *(BYTE*)(pattern);
                if (addr != *x && *mask != '?')
                    return FALSE;
            }

            return TRUE;
        };

        for (auto x = 0; x < size - strlen(mask); x++) {

            auto addr = (PBYTE)module + x;
            if (checkMask(addr, pattern, mask))
                return reinterpret_cast<T>(addr);
        }

        return static_cast<T>(0);
    }

    inline std::vector<uint8_t> PatchMemory(void* address, const void* patch, size_t size)
    {
        std::vector<uint8_t> original(size);
        memcpy(original.data(), address, size);

        DWORD oldProtect;

        VirtualProtect(address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
        memcpy(address, patch, size);
        VirtualProtect(address, size, oldProtect, &oldProtect);

        return original;
    }

}