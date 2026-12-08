#pragma once
#include <d3d11.h>
#include <string>

namespace underlay::render {
	class DebugOverlay {
		public:
			DebugOverlay(ID3D11Device* device, ID3D11DeviceContext* context);
			~DebugOverlay();
                        DebugOverlay(const DebugOverlay&) = delete;
                        DebugOverlay& operator=(const DebugOverlay&) = delete;
                        void Draw(ID3D11RenderTargetView* target, UINT width, UINT height, const std::string& title, const std::string& error, float deltaSeconds);
		private:
			ID3D11DeviceContext* context_ = nullptr;
	};
}