#include "render/SwapTarget.h"
#include "core/ThrowIfFailed.h"
namespace underlay::render {
using core::ThrowIfFailed;
using Microsoft::WRL::ComPtr;
SwapTarget::SwapTarget(ID3D11Device* device, HWND window, UINT width, UINT height)
    : window_(window), width_(width), height_(height) {
    ComPtr<IDXGIDevice> dxgiDevice;
    ThrowIfFailed(device->QueryInterface(IID_PPV_ARGS(&dxgiDevice)), "QueryInterface(IDXGIDevice)");
    ComPtr<IDXGIAdapter> adapter;
    ThrowIfFailed(dxgiDevice->GetAdapter(&adapter), "GetAdapter");
    ComPtr<IDXGIFactory2> factory;
    ThrowIfFailed(adapter->GetParent(IID_PPV_ARGS(&factory)), "GetParent(IDXGIFactory2)");
    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Width = width;  
    desc.Height = height;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    ThrowIfFailed(factory->CreateSwapChainForHwnd(device, window_, &desc, nullptr, nullptr, &swapChain_),"CreateSwapChainForHwnd");
    factory->MakeWindowAssociation(window_, DXGI_MWA_NO_WINDOW_CHANGES);
    ComPtr<ID3D11Texture2D> backBuffer;
    ThrowIfFailed(swapChain_->GetBuffer(0, IID_PPV_ARGS(&backBuffer)), "GetBuffer");
    ThrowIfFailed(device->CreateRenderTargetView(backBuffer.Get(), nullptr, &target_), "CreateRenderTargetView");
}
void SwapTarget::Clear(ID3D11DeviceContext* context, const float color[4]) {context->ClearRenderTargetView(target_.Get(), color);
}
HRESULT SwapTarget::Present(UINT syncInterval) { return swapChain_->Present(syncInterval, 0); }
}