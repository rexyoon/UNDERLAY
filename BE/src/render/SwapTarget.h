#pragma once
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>
namespace underlay::render {
	class SwapTarget {
		public: 
			SwapTarget(ID3D11Device* device, HWND window, UINT width, UINT height);
                    void Clear(ID3D11DeviceContext* context, const float color[4]);
					HRESULT Present(UINT syncInterval);
		private:
			HWND window_ = nullptr;
			Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain_;
                        Microsoft::WRL::ComPtr<ID3D11RenderTargetView> target_;
	};
}