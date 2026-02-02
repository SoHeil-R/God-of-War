#include <pch.h>
#include "hooks.h"

void hooks::initialize()
{
	MH_Initialize();
	MainModule = GetModuleHandleA(NULL);

#ifdef _GOWR
	GOWR::init();
#else
	GOW::init();
#endif

	MH_EnableHook(MH_ALL_HOOKS);
}

void hooks::shutdown()
{
	InfiniteArrow(false);
	MH_DisableHook(MH_ALL_HOOKS);
	MH_RemoveHook(MH_ALL_HOOKS);
}