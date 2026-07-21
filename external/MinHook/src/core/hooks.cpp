#include "hooks.h"
#include "../features/visuals.h"
#include "../utils/logger.h"
#include "../utils/pattern.h"

namespace Hooks
{
    void Init()
    {
        MH_Initialize();

        // Present Hook (GameOverlayRenderer64.dll)
        auto present = Pattern::Find("gameoverlayrenderer64.dll", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 55 41 54 41 55 41 56 41 57 48 8B EC 48 83 EC");
        if (present)
        {
            MH_CreateHook(reinterpret_cast<void*>(*present), &hkPresent, reinterpret_cast<void**>(&oPresent));
            MH_EnableHook(reinterpret_cast<void*>(*present));
            Log::Info("Present hook installed successfully");
        }
    }

    void Shutdown()
    {
        MH_DisableHook(MH_ALL_HOOKS);
        MH_Uninitialize();
    }

    HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
    {
        Visuals::Render(pSwapChain);   // We'll update this in visuals.cpp
        return oPresent(pSwapChain, SyncInterval, Flags);
    }
}