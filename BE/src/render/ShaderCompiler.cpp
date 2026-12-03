#include "render/ShaderCompiler.h"

#include <d3dcompiler.h>
#include <spdlog/spdlog.h>

#include <format>
#include <fstream>
#include <iterator>
#include <stdexcept>

#include "core/Paths.h"
#include "core/StringConvert.h"

namespace underlay::render {

using Microsoft::WRL::ComPtr;

std::optional<std::string> ReadTextFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return std::nullopt;
    }
    std::string text(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>{});
    // 편집기가 붙이는 UTF-8 BOM(EF BB BF)은 컴파일러가 "Illegal character"로 거부한다 → 떼어 낸다
    if (text.starts_with("\xEF\xBB\xBF")) {
        text.erase(0, 3);
    }
    return text;
}

CompileResult CompileShader(std::string_view source, const std::string& sourceName, const char* target) {
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
    CompileResult result;
    ComPtr<ID3DBlob> messages;
    // include 처리기를 넘기지 않는다 → 패키지 셰이더의 #include는 오류 (프렐류드는 엔진이 앞에 붙인다)
    const HRESULT hr = D3DCompile(source.data(), source.size(), sourceName.c_str(), nullptr, nullptr, "main", target,
                                  flags, 0, &result.code, &messages);
    if (messages) {
        // 문구 버퍼는 끝에 '\0'이 있는 C 문자열
        result.messages = core::HideUserProfile(static_cast<const char*>(messages->GetBufferPointer()));
    }
    if (FAILED(hr)) {
        result.code.Reset();
        if (result.messages.empty()) {
            result.messages = std::format("D3DCompile failed (HRESULT 0x{:08X})", static_cast<unsigned long>(hr));
        }
    }
    return result;
}

ComPtr<ID3DBlob> CompileFileOrThrow(const std::filesystem::path& path, const char* target) {
    const std::string name = core::WideToUtf8(path.filename().wstring());
    const std::optional<std::string> source = ReadTextFile(path);
    if (!source) {
        throw std::runtime_error("cannot read shader " + name);
    }
    CompileResult result = CompileShader(*source, name, target);
    if (!result.Ok()) {
        throw std::runtime_error(std::format("compile {} failed:\n{}", name, result.messages));
    }
    if (!result.messages.empty()) {
        spdlog::warn("render: {} compiled with warnings:\n{}", name, result.messages);
    }
    return result.code;
}

}  // namespace underlay::render