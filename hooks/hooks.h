#pragma once
#include <MinHook.h>
  
struct RsData
{
	__int64 a1;
	int a2;
	int a3;
	char a4;
	__int64 a5;
	char a6;
};

using fn = void(*)();
// GOW
typedef char(__fastcall* HealthControl)(__int64 a1, float a2);
typedef __int64(__fastcall* HitControl)(__int64 a1, __int64* a2);
typedef __int64(__fastcall* ResourceChange)(__int64 a1, int a2, int a3, char a4, __int64 a5, char a6);

typedef __int64(__fastcall* DamageControl)(__int64 a1, __int64 a2, __int64 a3);
typedef float(__fastcall* GMaxHealth)(__int64 a1, __int64 a2);

// GOWR
typedef __int64(__fastcall* TestDef)(__int64 a1, __int64 a2);
typedef __int64(__fastcall* InResourceManager)(volatile signed __int32* a1, __int64 a2, signed int a3, char a4, char a5, char a6, char a7, __int64 a8, char a9);
typedef __int64(__fastcall* GetNameAndDescription)(__int64 a1);

extern void AddResource(int index, int amount);
extern void InfiniteArrow(bool toggle);

namespace hooks
{
	inline HMODULE MainModule{ 0 };

	namespace GOW
	{
		inline uintptr_t GoPlayer{ 0 };
		inline HealthControl HealthController{};
		inline HitControl HitController{};
		inline ResourceChange ResourceChangeManager{};
		inline std::map<int, RsData> Resources;

		namespace Arrow
		{
			inline bool Patched{ false };
			inline uintptr_t Address{ 0 };
			inline std::vector<uint8_t> OriginalBytes;
		}

		namespace internal
		{
			inline GMaxHealth GetMaxHealth;
			inline ResourceChange ResourceManager;
		}
		
		void init();
	}

	namespace GOWR
	{
		inline InResourceManager ResourceManager{};

		namespace internal
		{
			inline GetNameAndDescription GetName;
		}


		void init();
	}

	void initialize();
	void shutdown();

}