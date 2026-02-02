#include <pch.h>
#include <hooks/hooks.h>

void GOW()
{
    std::cout << "Press F1 to toggle GodMode." << std::endl;
    std::cout << "Press F2 to toggle Multiply Resource." << std::endl;
    std::cout << "Press F3 to toggle Infinite Arrow." << std::endl;
    std::cout << "Hold both Shift keys to exit." << std::endl;

    while (true)
    {

        if (GetAsyncKeyState(VK_F1) & 1) {
            Settings.godmode = !Settings.godmode;
            printf("[%s] GodMode %s.\n", (Settings.godmode ? "+" : "-"), (Settings.godmode ? "Enabled" : "Disabled"));
            Beep(800, 500);
        }

        if (GetAsyncKeyState(VK_F2) & 1) {
            Settings.multiply_res = !Settings.multiply_res;
            printf("[%s] Multiply Resource %s.\n", (Settings.multiply_res ? "+" : "-"), (Settings.multiply_res ? "Enabled" : "Disabled"));
            Beep(800, 500);
        }

        if (GetAsyncKeyState(VK_F3) & 1) {
            Settings.inf_arrows = !Settings.inf_arrows;
            InfiniteArrow(Settings.inf_arrows);
            printf("[%s] Infinite Arrow %s.\n", (Settings.inf_arrows ? "+" : "-"), (Settings.inf_arrows ? "Enabled" : "Disabled"));
            Beep(800, 500);
        }

        if (GetAsyncKeyState(VK_RSHIFT) & 0x8000 && GetAsyncKeyState(VK_LSHIFT) & 0x8000) {
            std::cout << "Unloaded!" << std::endl;
            break;
        }

        Sleep(1);
    }

}

void GOWR()
{
    std::cout << "Press F1 to toggle Free shop." << std::endl;

    while (true)
    {
        if (GetAsyncKeyState(VK_F1) & 1) {
            Settings.free_shop = !Settings.free_shop;
            printf("[%s] Free shop %s.\n", (Settings.free_shop ? "+" : "-"), (Settings.free_shop ? "Enabled" : "Disabled"));
            Beep(800, 500);
        }

        if (GetAsyncKeyState(VK_RSHIFT) & 0x8000 && GetAsyncKeyState(VK_LSHIFT) & 0x8000) {
            break;
        }

        Sleep(1);
    }
}

DWORD MainThread(HMODULE Module)
{
    AllocConsole();
    FILE* Dummy;
    freopen_s(&Dummy, "CONOUT$", "w", stdout);
    freopen_s(&Dummy, "CONIN$", "r", stdin);
    std::cout << "Loaded" << std::endl;

    BaseAddress = (uintptr_t)GetModuleHandleA(NULL);

    system("cls");

    hooks::initialize();

#ifdef _GOWR
    GOWR();
#else
    GOW();
#endif

    hooks::shutdown();
    std::cout << "Unloaded!" << std::endl;

    //SetWindowLongPtrW(render::window, GWLP_WNDPROC, (LONG_PTR)render::og_wndproc);

    FreeLibraryAndExitThread(Module, 0);
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, 0);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

