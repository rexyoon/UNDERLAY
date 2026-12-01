#pragma once
#include <d3d11.h>
#include <wrl/client.h>
#include <filesystem>
namespace underlay::render {
	class FullscreenPass {
		public:
			FullscreenPass(ID3D11Device* device, const std::filesystem::path& vsPath, const std::filesystem::path& psPath);
            FullscreenPass(const FullscreenPass&) = delete;
			FullscreenPass& operator=(const FullscreenPass&) = delete;
			
			void Draw(ID3D11DeviceContext* context, ID3D11RenderTargetView* target, UINT width, UINT height,
                                  float seconds, UINT index);
			private:
				Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader_;
				Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader_;
                Microsoft::WRL::ComPtr<ID3D11Buffer> constants_;
	};
}