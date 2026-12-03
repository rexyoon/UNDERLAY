#pragma once
#include <d3d11.h>
#include <filesystem>
#include <string>
#include <string_view>
#include "library/Package.h"
#include "library/PropertyValue.h"
#include "wallpaper/FrameInput.h"

namespace underlay::render {
class FullscreenPass;
}
namespace underlay::wallpaper {
	struct RenderContext {
		ID3D11Device* device = nullptr;
		ID3D11DeviceContext* context = nullptr;
		const render::FullscreenPass* fullscreen = nullptr;
                std::filesystem::path shaderDir;
	};
	class IWallpaper {
        public:
            virtual ~IWallpaper() = default;
            virtual void Load(const library::Package& package, const std::filesystem::path& folder,
                              const RenderContext& context) = 0;
            virtual void Resize(UINT width, UINT height) = 0;
            virtual void SetProperty(std::string_view key, const library::PropertyValue& value) = 0;
            virtual void Update(const FrameInput& input) = 0;
            virtual void Draw(ID3D11RenderTargetView* target) = 0;
            virtual void SetPaused(bool paused) = 0;
            virtual const std::string& Error() const = 0;
        };
}