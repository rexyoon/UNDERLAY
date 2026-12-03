#pragma once
#include <d3dcommon.h>
#include <wrl/client.h>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace underlay::render {
	struct CompileResult {
    Microsoft::WRL::ComPtr<ID3DBlob> code;
    std::string messages;
    bool Ok() const { return code != nullptr; }
	};
        std::optional<std::string> ReadTextFile(const std::filesystem::path& path);
        CompileResult CompileShader(std::string_view source, const std::string& sourceName, const char* target);
        Microsoft::WRL::ComPtr<ID3DBlob> CompileFileOrThrow(const std::filesystem::path& path, const char* target);
        }