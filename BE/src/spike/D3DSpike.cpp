#include <windows.h>

#include <d3d11.h>
#include <dxgi1_3.h>
#include <wrl/client.h>

#include <spdlog/spdlog.h>

#include <exception>
#include <stdexcept>

#include "core/Log.h"
#include "core/ThrowIfFailed.h"
#include "core/Win32Handle.h"
#include "desktop/DesktopHost.h"

namespace {
	using Microsoft::WRL::ComPtr;
	using underlay::core::ThrowIfFailed;
        constexpr wchar_t kClassName[] = L"UnderlaySpikeWindow";
        constexpr ULONGLONG kRunMs = 10'000;

        underlay::core::UniqueWindow CreateSpikeWindow(HINSTANCE instance) {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = DefWindowProcW;
            wc.hInstance = instance;
            wc.lpszClassName = kClassName;
            if (RegisterClassExW(&wc) == 0) {
                underlay::core::ThrowLastError("RegisterClassExW");
            }
        underlay::core::UniqueWindow window(CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClassName,
                                                            L"UNDERLAY spike", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                                            instance, nullptr));
        if (!window) {
            underlay::core::ThrowLastError("CreateWindowExW");
        }
        return window;
        }
int RunSpike(HINSTANCE instance) { 
    const auto window = CreateSpikeWindow(instance);
    // 주 모니터: 왼쪽 위가 화면 원점(0,0)이고, 크기는 SM_CXSCREEN·SM_CYSCREEN
    const RECT primary{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    underlay::desktop::DesktopHost host(window.get(), primary);
    if (!host.Attach()) {
        throw std::runtime_error("desktop attach failed (window tree is in the log)");
    }
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ThrowIfFailed(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
    nullptr, 0, D3D11_SDK_VERSION, &device, nullptr, &context),
    "D3D11CreateDevice");
    ComPtr<IDXGIFactory2> factory;
    ThrowIfFailed(CreateDXGIFactory2(0, IID_PPV_ARGS(&factory)), "CreateDXGIFactory2");
    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.SwapEffect =DXGI_SWAP_EFFECT_FLIP_DISCARD;
    ComPtr<IDXGISwapChain1> swapChain;
    ThrowIfFailed(factory->CreateSwapChainForHwnd(device.Get(), window.get(), &desc, nullptr, nullptr, &swapChain),
                  "CreateSwapChainForHwnd");
    ComPtr<ID3D11Texture2D> backBuffer;
    ThrowIfFailed(swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer)), "GetBuffer");
    ComPtr<ID3D11RenderTargetView> target;
    ThrowIfFailed(device->CreateRenderTargetView(backBuffer.Get(), nullptr, &target), "CreateRenderTargetView");
    spdlog::info("spike: swap chain ready (flip discard, hwnd), layout {}", underlay::desktop::ToString(host.Layout()));
    constexpr float kColors[2][4] = {{0.9f, 0.2f, 0.4f, 1.0f}, {0.1f, 0.7f, 0.5f, 1.0f}};
    const ULONGLONG start = GetTickCount64();
    UINT frames = 0;
    MSG msg{};
    while (GetTickCount64() - start < kRunMs) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            DispatchMessageW(&msg);
        }
        const ULONGLONG second = (GetTickCount64() - start) / 1000;
        context->ClearRenderTargetView(target.Get(), kColors[second % 2]);
        ThrowIfFailed(swapChain->Present(1, 0), "Present");
        ++frames;
    }
    spdlog::info("spike: presented {} frames in {} ms", frames, kRunMs);
    return 0;
}
}
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    try {
        underlay::core::InitLog();
        spdlog::info("D3D spike starting");
        const int exitCode = RunSpike(instance);
        underlay::core::ShutdownLog();
        return exitCode;
    } catch (const std::exception& e) {
        spdlog::critical("spike fatal: {}", e.what());
        underlay::core::ShutdownLog();
        return 1;
    }
}