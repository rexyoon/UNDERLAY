#include "render/FullscreenPass.h"
#include "core/ThrowIfFailed.h"
#include "render/ShaderCompiler.h"

namespace underlay::render {
FullscreenPass::FullscreenPass(ID3D11Device* device, const std::filesystem::path& vsPath) {
    const Microsoft::WRL::ComPtr<ID3DBlob> vs = CompileFileOrThrow(vsPath, "vs_5_0");
    core::ThrowIfFailed(device->CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr, &vertexShader_),
                        "CreateVertexShader");
}

void FullscreenPass::Draw(ID3D11DeviceContext* context, ID3D11RenderTargetView* target, UINT width,
                          UINT height) const {
    const D3D11_VIEWPORT viewport{0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, 1.0f};
    context->RSSetViewports(1, &viewport);
    context->OMSetRenderTargets(1, &target, nullptr);
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(vertexShader_.Get(), nullptr, 0);
    context->Draw(3, 0);
}
}  