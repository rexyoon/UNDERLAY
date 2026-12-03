#include "wallpaper/ShaderWallpaper.h"

#include <cstring>
#include <optional>
#include <utility>

#include "core/StringConvert.h"
#include "core/ThrowIfFailed.h"
#include "library/PropertyLayout.h"
#include "render/FullscreenPass.h"
#include "render/ShaderCompiler.h"

namespace underlay::wallpaper {
namespace {

using core::ThrowIfFailed;
using Microsoft::WRL::ComPtr;

// 프렐류드 + 조절값 이름 매크로 + 패키지 소스. #line으로 오류 줄 번호를 패키지 파일 기준으로 되돌린다
std::string BuildSource(const std::string& prelude, const library::Package& package, const std::string& body) {
    std::string source = prelude;
    source += "\n";
    source += library::MakePropertyDefines(library::LayoutProperties(package.properties));
    source += "#line 1 \"" + package.entry + "\"\n";
    source += body;
    return source;
}

}  // namespace

void ShaderWallpaper::Load(const library::Package& package, const std::filesystem::path& folder,
                           const RenderContext& context) {
    context_ = context;
    const std::optional<std::string> prelude = render::ReadTextFile(context.shaderDir / L"prelude.hlsli");
    const std::optional<std::string> body = render::ReadTextFile(folder / core::Utf8ToWide(package.entry));
    if (!prelude || !body) {
        error_ = "cannot read " + (prelude ? package.entry : std::string("prelude.hlsli"));
        return;  // 이전 셰이더로 계속 그린다
    }
    const render::CompileResult result =
        render::CompileShader(BuildSource(*prelude, package, *body), package.entry, "ps_5_0");
    if (!result.Ok()) {
        error_ = result.messages;
        return;
    }
    ComPtr<ID3D11PixelShader> shader;
    ThrowIfFailed(context.device->CreatePixelShader(result.code->GetBufferPointer(), result.code->GetBufferSize(),
                                                    nullptr, &shader),
                  "CreatePixelShader");
    pixelShader_ = std::move(shader);
    if (!constants_) {
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth = sizeof(FrameConstants);
        desc.Usage = D3D11_USAGE_DYNAMIC;  // 매 프레임 CPU가 덮어쓴다
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        ThrowIfFailed(context.device->CreateBuffer(&desc, nullptr, &constants_), "CreateBuffer(frame constants)");
    }
    defs_ = package.properties;
    values_.clear();
    for (const library::PropertyDef& def : defs_) {
        values_.push_back(def.defaultValue);
    }
    props_ = library::PackValues(defs_, values_);
    error_.clear();
}

void ShaderWallpaper::Resize(UINT width, UINT height) {
    width_ = width;
    height_ = height;
}

void ShaderWallpaper::SetProperty(std::string_view key, const library::PropertyValue& value) {
    for (size_t i = 0; i < defs_.size(); ++i) {
        // 이름이 같고 종류(float / Color)도 같을 때만 받는다
        if (defs_[i].key == key && defs_[i].defaultValue.index() == value.index()) {
            values_[i] = value;
            props_ = library::PackValues(defs_, values_);
            return;
        }
    }
}

void ShaderWallpaper::Update(const FrameInput& input) {
    frame_ = MakeFrameConstants(input, static_cast<float>(width_), static_cast<float>(height_), props_);
}

void ShaderWallpaper::Draw(ID3D11RenderTargetView* target) {
    ID3D11DeviceContext* dc = context_.context;
    if (!pixelShader_) {
        constexpr float kBlack[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        dc->ClearRenderTargetView(target, kBlack);  // 한 번도 컴파일에 성공하지 못했을 때
        return;
    }
    D3D11_MAPPED_SUBRESOURCE mapped{};
    ThrowIfFailed(dc->Map(constants_.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "Map(frame constants)");
    std::memcpy(mapped.pData, &frame_, sizeof(frame_));
    dc->Unmap(constants_.Get(), 0);

    dc->PSSetShader(pixelShader_.Get(), nullptr, 0);
    ID3D11Buffer* const buffers[] = {constants_.Get()};
    dc->PSSetConstantBuffers(0, 1, buffers);
    context_.fullscreen->Draw(dc, target, width_, height_);
}

void ShaderWallpaper::SetPaused(bool /*paused*/) {
    // 셰이더는 멈출 것이 없다: 렌더 스레드가 시간을 멈추고 그리지 않는다
}

}  // namespace underlay::wallpaper