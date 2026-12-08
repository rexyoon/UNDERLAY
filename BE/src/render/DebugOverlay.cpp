#include "render/DebugOverlay.h"
#include <imgui.h>
#include <imgui_impl_dx11.h>
#include <stdexcept>

namespace underlay::render {
	DebugOverlay::DebugOverlay(ID3D11Device* device, ID3D11DeviceContext* context) :
		context_(context) {
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.IniFilename = nullptr;
		io.Fonts->AddFontDefaultVector();
		ImGuiStyle& style = ImGui::GetStyle();
		style.FontSizeBase = 20.0f;
		style.WindowRounding = 6.0f;
		style.WindowPadding = ImVec2(14.0f, 12.0f);
		if (!ImGui_ImplDX11_Init(device, context)) {
			ImGui::DestroyContext();
                    throw std::runtime_error("ImGui_ImplDX11_Init failed");
				}
	}
	DebugOverlay::~DebugOverlay() {
		ImGui_ImplDX11_Shutdown();
            ImGui::DestroyContext();
	}
	void DebugOverlay::Draw(ID3D11RenderTargetView* target, UINT width, UINT height, const std::string& title, const std::string& error, float deltaSeconds) {
		if (error.empty()) {
                return;
		}
                ImGuiIO& io = ImGui::GetIO();
                io.DisplaySize = ImVec2(static_cast<float>(width), static_cast<float>(height));
                io.DeltaTime = deltaSeconds > 0.0f ? deltaSeconds : 1.0f / 60.0f; 
				ImGui_ImplDX11_NewFrame();
				ImGui::NewFrame();
                ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - 24.0f, 24.0f), ImGuiCond_Always,ImVec2(1.0f, 0.0f));
                ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x * 0.5f, 0.0f)); 
				ImGui::SetNextWindowBgAlpha(0.85f);
                constexpr ImGuiWindowFlags kFlags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings |ImGuiWindowFlags_NoFocusOnAppearing;
                                ImGui::Begin("shader error", nullptr, kFlags);
                                ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.4f, 1.0f), "Shader error: %s", title.c_str());
                                ImGui::Separator();
                                ImGui::TextWrapped("%s", error.c_str());
                                ImGui::Separator();
                                ImGui::TextDisabled("Keeping the previous image. Fix the file and save to reload.");
                                ImGui::End();
                                ImGui::Render();
								context_->OMSetRenderTargets(1, &target, nullptr);
                                ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	}
}