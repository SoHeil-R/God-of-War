#include <pch.h>
#include "hooks.h"

using namespace hooks;

const char* GetEntityName(uintptr_t ent, int stage = 0)
{
	char buffer[16];
	switch (stage)
	{
	case 0:
	{
		auto Soldier = read<uintptr_t>(ent + 0x10);
		if (!Soldier) return "";

		auto GameObject = read<uintptr_t>(Soldier + 0x8);
		if (!GameObject) return "";

		auto NameTable = read<uintptr_t>(GameObject + 0x30);
		if (!NameTable) return "";

		memcpy(buffer, PVOID(NameTable + 0x20), sizeof(buffer));

		break;
	}
	case 1:
	{
		auto GameObject = read<uintptr_t>(ent + 0x8);
		if (!GameObject) return "";

		auto NameTable = read<uintptr_t>(GameObject + 0x30);
		if (!NameTable) return "";

		memcpy(buffer, PVOID(NameTable + 0x20), sizeof(buffer));

		break;
	}
	}

	return buffer;
}

float GetMaxHealth(uintptr_t ent)
{
	uintptr_t v3;

	if (ent == 0)
		v3 = read<uintptr_t>(GOW::GoPlayer + 0x8);
	else
		v3 = read<uintptr_t>(ent + 0x10);

	auto v4 = read<uintptr_t>(v3 + 0x380);
	auto v5 = read<uintptr_t>(v3 + 0x378);
	float health = GOW::internal::GetMaxHealth(v5, v4 + 0x8);
	return health;
}

char HealthControllerHook(__int64 a1, float a2)
{
	return GOW::HealthController(a1, a2);
}

__int64 HitControllerHook(__int64 a1, __int64* a2)
{
	if (Settings.godmode)
	{
		auto v2 = read<uintptr_t>(a1 + 0x90);
		auto v61 = read<uintptr_t>(a1 + 0x70);

		// On Player Hit
		if (v2)
		{
			auto v5 = read<uintptr_t>(a1 + 0x38);
			if (v5)
			{
				auto v60 = read<uintptr_t>(v2 + 0x3A58);
				if (v60)
				{
					auto e1 = read<uintptr_t>(a1 + 0x70);
					auto e2 = read<uintptr_t>(a1 + 0x90);
					if (!e2) goto CONTINUE;

					auto name = GetEntityName(e2, 1);
					if (std::strcmp(name, "goheroa00") == 0)
						return 0;
					//std::cout << "On Player Hit" << (uintptr_t*)e1 << " - " << (uintptr_t*)e2 << std::endl;

					return GOW::HitController(a1, a2);
				}
			}
		}

		// On Enemy Hit
		if (v61)
		{
			auto v62 = read<uintptr_t>(v61 + 0x3A58);
			if (v62)
			{
				auto e1 = read<uintptr_t>(a1 + 0x70);
				auto e2 = read<uintptr_t>(a1 + 0x90);
				if (!e2) goto CONTINUE;
				auto name = GetEntityName(e2, 1);
				if (std::strcmp(name, "goheroa00") == 0)
					return 0;
				//std::cout << "On Enemy Hit" << (uintptr_t*)e1 << " - " << (uintptr_t*)e2 << std::endl;
			}
		}
	}


CONTINUE:
	return GOW::HitController(a1, a2);
}

__int64 ResourceChangeHook(__int64 a1, int a2, int a3, char a4, __int64 a5, char a6)
{
	if (Settings.multiply_res)
	{
		RsData rd{ a1, a2, a3, a4, a5, a6 };
		GOW::Resources.emplace(a2, rd);;
		if (a3 > 0 && GOW::GoPlayer)
		{
			a3 *= 10;
		}
		std::cout << (uintptr_t*)a1 << " - " << a2 << " - " << a3 << " - " << a4 << " - " << a5 << " - " << a6 << std::endl;
	}
	return GOW::ResourceChangeManager(a1, a2, a3, a4, a5, a6);
}

void AddResource(int index, int amount)
{
	auto it = GOW::Resources.find(index);
	if (it != GOW::Resources.end())
	{
		auto rs = it->second;
		GOW::internal::ResourceManager(rs.a1, rs.a2, amount, rs.a4, rs.a5, rs.a6);
	}
}

void InfiniteArrow(bool toggle)
{
	if (toggle && !GOW::Arrow::Patched)
	{
		BYTE Patch[5] = { 0x90, 0x90, 0x90, 0x90, 0x90 };
		GOW::Arrow::Patched = true;
		GOW::Arrow::OriginalBytes = utils::PatchMemory((void*)GOW::Arrow::Address, Patch, 5);
	}
	else if (!toggle && GOW::Arrow::Patched)
	{
		GOW::Arrow::Patched = false;
		utils::PatchMemory((void*)GOW::Arrow::Address, GOW::Arrow::OriginalBytes.data(), GOW::Arrow::OriginalBytes.size());
	}
}

void GOW::init()
{

	HealthController = utils::GetPatternAddress<HealthControl>(MainModule, "\x48\x8B\xC4\x53\x48\x81\xEC\x00\x00\x00\x00\x80\x79\x00\x00\x48\x8B\xD9\x44\x0F\x29\x40", "xxxxxxx????xx??xxxxxxx");
	HitController = utils::GetPatternAddress<HitControl>(MainModule, "\x40\x53\x57\x41\x56\x48\x81\xEC\x00\x00\x00\x00\x0F\x29\xBC\x24", "xxxxxxxx????xxxx");
	ResourceChangeManager = reinterpret_cast<ResourceChange>(BaseAddress + 0x6D6A40);
	GOW::Arrow::Address = utils::GetPatternAddress<uintptr_t>(hooks::MainModule, "\xF3\x0F\x11\x73\x00\x74", "xxxx?x");

	internal::GetMaxHealth = utils::GetPatternAddress<GMaxHealth>(MainModule, "\x40\x53\x48\x83\xEC\x00\x48\x8B\xDA\xE8\x00\x00\x00\x00\x80\x7B\x00\x00\x0F\x28\xC8", "xxxxx?xxxx????xx??xxx");
	internal::ResourceManager = reinterpret_cast<ResourceChange>(BaseAddress + 0x8BDF40);
	GoPlayer = read<uintptr_t>(BaseAddress + 0x22E7D50);

	MH_CreateHook(HealthController, &HealthControllerHook, (LPVOID*)&HealthController);
	MH_CreateHook(HitController, &HitControllerHook, (LPVOID*)&HitController);
	MH_CreateHook(ResourceChangeManager, &ResourceChangeHook, (LPVOID*)&ResourceChangeManager);
}