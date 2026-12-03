#pragma once
#include <d3d11.h>
#include <wrl/client.h>
#include <filesystem>
namespace underlay::render {
	// 화면 전체를 덮는 삼각형 하나 (정점 셰이더만 가진다). 픽셀 셰이더·상수 버퍼는 부르는 쪽이 먼저 묶는다
	class FullscreenPass {
		public:
			FullscreenPass(ID3D11Device* device, const std::filesystem::path& vsPath);
            FullscreenPass(const FullscreenPass&) = delete;
			FullscreenPass& operator=(const FullscreenPass&) = delete;
			
			void Draw(ID3D11DeviceContext* context, ID3D11RenderTargetView* target, UINT width, UINT height) const;
			private:
				Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader_;
	};
}