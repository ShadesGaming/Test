#pragma once
#include <d3d11.h>

namespace Visuals
{
    void Init(IDXGISwapChain* swapChain);
    void Render(IDXGISwapChain* swapChain);
    void Shutdown();
}