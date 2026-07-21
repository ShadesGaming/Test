#include <windows.h>
#include "hooks.h"
#include "interfaces.h"
#include "../utils/logger.h"

DWORD WINAPI MainThread(LPVOID lpParam)
{
    Log::Init("cs2-internal.log");
    Log::Info("CS2 Internal Loaded");

    Interfaces::Init();
    Hooks::Init();

    while (!GetAsyncKeyState(VK_END))
        Sleep(10);

    Hooks::Shutdown();
    Log::Info("Unloading...");

    FreeLibraryAndExitThread(static_cast<HMODULE>(lpParam), 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, MainThread, hModule, 0, nullptr);
    }
    return TRUE;
}