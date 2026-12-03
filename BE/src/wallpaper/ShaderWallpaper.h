#pragma once
#include <d3d11.h>
#include <wrl/client.h>
#include <array>
#include <string>
#include <vector>
#include "wallpaper/FrameConstants.h"
#include "wallpaper/IWallpaper.h"

namespace underlay::wallpaper {
	class ShaderWallpaper final : public IWallpaper {
		public:
			void Load(const library::Package& package, const std::filesystem::path& folder, const RenderContext& context) override;
			void Resize(UINT width, UINT height) override;
			void SetProperty(std::string_view key, const library::PropertyValue& value) override;
			void Update(const FrameInput& input) override;
			void Draw(ID3D11RenderTargetView* target) override;
void SetPaused(bool paused) override;
const std::string& Error() const override { return error_; }
		private:
			RenderContext context_;
			UINT width_ = 0;
			UINT height_ = 0;
			Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader_;
			Microsoft::WRL::ComPtr<ID3D11Buffer> constants_;
			std::vector<library::PropertyDef> defs_;
			std::vector<library::PropertyValue> values_;
			std::array<float, kPropertyFloats> props_{};
			FrameConstants frame_;
			std::string error_;
	};
}