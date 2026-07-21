#pragma once
#include <MinHook.h>
#include <d3d11.h>

namespace Hooks
{
    void Init();
    void Shutdown();

    using PresentFn = HRESULT(__stdcall*)(IDXGISwapChain*, UINT, UINT);
    inline PresentFn oPresent = nullptr;

    HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
}