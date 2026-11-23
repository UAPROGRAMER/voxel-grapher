#include "../graphics/imgui.hpp"
#include "gui.hpp"

void GUI::errorPopup(const GUIBusIn& busIn, GUIBusOut& busOut) {
  if (ImGui::BeginPopupModal("Function Error", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::PushTextWrapPos(600);
    ImGui::TextWrapped("%s", errorText.c_str());
    ImGui::PopTextWrapPos();

    if (ImGui::Button("Ok")) ImGui::CloseCurrentPopup();

    ImGui::EndPopup();
  }
}