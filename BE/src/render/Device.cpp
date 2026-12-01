#include "render/Device.h"
#include <dxgi.h>
#include <spdlog/spdlog.h>
#include "core/StringConvert.h"
#include "core/ThrowIfFailed.h"

namespace underlay::render {
namespace {
using Microsoft::WRL::ComPtr;
HRESULT CreateDevice(UINT flags, ID3D11Device** device, ID3D11DeviceContext** context) {
    return D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, nullptr, 0, D3D11_SDK_VERSION, device,
                             nullptr, context);
}
void LogAdapter(ID3D11Device* device) {
    ComPtr<IDXGIDevice> dxgiDevice;
    ComPtr<IDXGIAdapter> adapter;
    DXGI_ADAPTER_DESC desc{};
    if (SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&dxgiDevice))) && SUCCEEDED(dxgiDevice->GetAdapter(&adapter)) &&
        SUCCEEDED(adapter->GetDesc(&desc))) {
        spdlog::info("render: adapter {}", core::WideToUtf8(desc.Description));
    }
}
}  
Device::Device() {
    const UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#ifdef _DEBUG
    if (SUCCEEDED(CreateDevice(flags | D3D11_CREATE_DEVICE_DEBUG, &device_, &context_))) {
        spdlog::info("render: device created with debug layer");
        LogAdapter(device_.Get());
        return;
    }
    spdlog::warn("render: debug layer unavailable, creating device without it");
#endif
    core::ThrowIfFailed(CreateDevice(flags, &device_, &context_), "D3D11CreateDevice");
    LogAdapter(device_.Get());
}

Device::~Device() {
#ifdef _DEBUG
    context_->ClearState();
    context_->Flush();
    context_.Reset();
    ComPtr<ID3D11Debug> debug;
    if (SUCCEEDED(device_.As(&debug))) {
        debug->ReportLiveDeviceObjects(D3D11_RLDO_SUMMARY | D3D11_RLDO_IGNORE_INTERNAL);
    }
#endif
}

}