#include <pch.h>
#include "hooks.h"

using namespace hooks;

__int64 ResourceManagerhk(volatile signed __int32* a1, __int64 a2, signed int a3, char a4, char a5, char a6, char a7, __int64 a8, char a9)
{
    if (a3 < 0 &&  Settings.free_shop)
    {
        a3 = 0;
    }

    return GOWR::ResourceManager(a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

void GOWR::init()
{
    ResourceManager = utils::GetPatternAddress<InResourceManager>(MainModule, "\x48\x89\x5C\x24\x00\x48\x89\x6C\x24\x00\x48\x89\x74\x24\x00\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x00\x80\xBC\x24", "xxxx?xxxx?xxxx?xxxxxxxxxxxx?xxx");

	MH_CreateHook(ResourceManager, &ResourceManagerhk, (LPVOID*)&ResourceManager);

	internal::GetName = reinterpret_cast<GetNameAndDescription>(BaseAddress + 0xCC3A20);

}