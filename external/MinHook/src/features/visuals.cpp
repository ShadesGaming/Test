#include "visuals.h"
#include "../utils/logger.h"
#include <imgui.h>
#include <imgui_impl_dx11.h>
#include <imgui_impl_win32.h>

namespace Menu
{
    bool BunnyHop = false;
    bool ESP = true;
}

namespace Visuals
{
    static ID3D11Device* g_Device = nullptr;
    static ID3D11DeviceContext* g_Context = nullptr;
    static ID3D11RenderTargetView* g_RenderTarget = nullptr;

    void Init(IDXGISwapChain* swapChain)
    {
        swapChain->GetDevice(__uuidof(ID3D11Device), (void**)&g_Device);
        g_Device->GetImmediateContext(&g_Context);

        DXGI_SWAP_CHAIN_DESC desc;
        swapChain->GetDesc(&desc);

        ID3D11Texture2D* pBackBuffer = nullptr;
        swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBackBuffer);
        g_Device->CreateRenderTargetView(pBackBuffer, nullptr, &g_RenderTarget);
        pBackBuffer->Release();

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui_ImplWin32_Init(desc.OutputWindow);
        ImGui_ImplDX11_Init(g_Device, g_Context);

        Log::Info("Visuals + Menu initialized");
    }

    void Render(IDXGISwapChain* swapChain)
    {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // Custom Menu Background
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(20, 20), ImVec2(420, 580), IM_COL32(15, 15, 25, 240), 8.0f);

        // Header
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(30, 30), IM_COL32(0, 255, 255, 255), "Hello MasterLoser :)");
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(260, 30), IM_COL32(255, 215, 0, 255), "LocalPlayer 40E2E090");

        // Left Column
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(40, 70), IM_COL32(255, 255, 255, 255), "Triggerbot:     OFF");
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(40, 95), IM_COL32(255, 255, 255, 255), "BunnyHop:     ");
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(190, 95), Menu::BunnyHop ? IM_COL32(0, 255, 0, 255) : IM_COL32(255, 255, 255, 255), Menu::BunnyHop ? "ON" : "OFF");

        ImGui::GetBackgroundDrawList()->AddText(ImVec2(40, 120), IM_COL32(255, 255, 255, 255), "ESP:           ");
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(190, 120), Menu::ESP ? IM_COL32(0, 255, 0, 255) : IM_COL32(255, 255, 255, 255), Menu::ESP ? "ON" : "OFF");

        // Right Column (example)
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(280, 70), IM_COL32(255, 255, 255, 255), "BackTrack: OFF");
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(280, 95), IM_COL32(0, 100, 255, 255), "BTChams: ON");

        // BunnyHop Toggle with NUMPAD1
        if (GetAsyncKeyState(VK_NUMPAD1) & 1)
            Menu::BunnyHop = !Menu::BunnyHop;

        ImGui::EndFrame();
        ImGui::Render();
        g_Context->OMSetRenderTargets(1, &g_RenderTarget, nullptr);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }

    void Shutdown()
    {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }
}