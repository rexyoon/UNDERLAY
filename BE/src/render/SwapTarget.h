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
                    // 빌려주는 포인터: 주인은 이 SwapTarget (target_이 들고 있다)
                    ID3D11RenderTargetView* Target() const { return target_.Get(); }
                    UINT Width() const { return width_; }
                    UINT Height() const { return height_; }
		private:
			HWND window_ = nullptr;
                        UINT width_ = 0;
                        UINT height_ = 0;
			Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain_;
                        Microsoft::WRL::ComPtr<ID3D11RenderTargetView> target_;
	};
}