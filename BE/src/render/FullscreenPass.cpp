#include "render/FullscreenPass.h"
#include <d3dcompiler.h>
#include <spdlog/spdlog.h>
#include <format>
#include <stdexcept>
#include <string>
#include "core/Paths.h"
#include "core/StringConvert.h"
#include "core/ThrowIfFailed.h"

namespace underlay::render {
namespace {
using core::ThrowIfFailed;
using Microsoft::WRL::ComPtr;

struct FrameConstants {
    float time;
    float width;
    float height;
    float monitor;
};
static_assert(sizeof(FrameConstants) % 16 == 0);

ComPtr<ID3DBlob> Compile(const std::filesystem::path& path, const char* target) {
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
    ComPtr<ID3DBlob> code;
    ComPtr<ID3DBlob> messages;
    const HRESULT hr = D3DCompileFromFile(path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "main", target,
                                          flags, 0, &code, &messages);
    const std::string text = core::HideUserProfile(
        messages ? std::string(static_cast<const char*>(messages->GetBufferPointer()), messages->GetBufferSize())
                 : std::string());
    const std::string name = core::WideToUtf8(path.filename().wstring());
    if (FAILED(hr)) {
        throw std::runtime_error(
            std::format("compile {} failed (HRESULT 0x{:08X}):\n{}", name, static_cast<unsigned long>(hr), text));
    }
    if (!text.empty()) {
        spdlog::warn("render: {} compiled with warnings:\n{}", name, text);
    }
    return code;
}
}  
FullscreenPass::FullscreenPass(ID3D11Device* device, const std::filesystem::path& vsPath,
                               const std::filesystem::path& psPath) {
    const ComPtr<ID3DBlob> vs = Compile(vsPath, "vs_5_0");
    ThrowIfFailed(device->CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr, &vertexShader_),
                  "CreateVertexShader");
    const ComPtr<ID3DBlob> ps = Compile(psPath, "ps_5_0");
    ThrowIfFailed(device->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &pixelShader_),
                  "CreatePixelShader");

    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = sizeof(FrameConstants);
    desc.Usage = D3D11_USAGE_DYNAMIC;  
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    ThrowIfFailed(device->CreateBuffer(&desc, nullptr, &constants_), "CreateBuffer(constants)");
}

void FullscreenPass::Draw(ID3D11DeviceContext* context, ID3D11RenderTargetView* target, UINT width, UINT height,
                          float seconds, UINT index) {
    D3D11_MAPPED_SUBRESOURCE mapped{};
    ThrowIfFailed(context->Map(constants_.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "Map(constants)");
    *static_cast<FrameConstants*>(mapped.pData) =
        FrameConstants{seconds, static_cast<float>(width), static_cast<float>(height), static_cast<float>(index)};
    context->Unmap(constants_.Get(), 0);

    const D3D11_VIEWPORT viewport{0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, 1.0f};
    context->RSSetViewports(1, &viewport);
    context->OMSetRenderTargets(1, &target, nullptr);
    context->IASetInputLayout(nullptr);  
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(vertexShader_.Get(), nullptr, 0);
    context->PSSetShader(pixelShader_.Get(), nullptr, 0);
    ID3D11Buffer* const buffers[] = {constants_.Get()};
    context->PSSetConstantBuffers(0, 1, buffers);
    context->Draw(3, 0);
}
}  