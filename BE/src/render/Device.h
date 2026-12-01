#pragma once
#include <d3d11.h>
#include <wrl/client.h>

namespace underlay::render {
	class Device {
		public:
			Device();
			~Device();
			Device(const Device&) = delete;
			Device& operator=(const Device&) = delete;
                        ID3D11Device* Get() const { return device_.Get(); }
                        ID3D11DeviceContext* Context() const { return context_.Get(); }
		private:
			Microsoft::WRL::ComPtr<ID3D11Device> device_;
			Microsoft::WRL::ComPtr<ID3D11DeviceContext> context_;
	};
}