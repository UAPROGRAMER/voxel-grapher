#include "imgui.hpp"

#include <stdio.h>

#include <cstdio>
#include <format>
#include <string>
#include <string_view>
#include <toml++/toml.hpp>

#include "imgui.h"

float parseFloat(const toml::table& table, std::string_view name,
                        float def) {
  return table[name].value<float>().value_or(def);
}

ImVec2 parseVec2(const toml::table& table, std::string_view name,
                        ImVec2 def) {
  ImVec2 res;
  res[0] = table[name].as_array()->get(0)->value<float>().value_or(def[0]);
  res[1] = table[name].as_array()->get(1)->value<float>().value_or(def[1]);
  return res;
}

ImGuiDir parseDir(const toml::table& table, std::string_view name,
                         ImGuiDir def) {
  auto dir = table["windowRounding"].value<std::string>();

  if (!dir.has_value()) return def;

  std::string dirStr = dir.value();
  if (dirStr == "None")
    return ImGuiDir_None;
  else if (dirStr == "Left")
    return ImGuiDir_Left;
  else if (dirStr == "Right")
    return ImGuiDir_Right;
  else if (dirStr == "Up")
    return ImGuiDir_Up;
  else if (dirStr == "Down")
    return ImGuiDir_Down;
  else
    return def;
}

ImVec4 parseColor(const toml::table& table, std::string_view name,
                         ImVec4 def) {
  auto colorStr = table["colors"][name].value<std::string>();

  if (!colorStr.has_value()) return def;

  int r;
  int g;
  int b;
  float a;

#ifdef _MSC_VER
  sscanf_s(colorStr->c_str(), "rgba(%i,%i,%i,%f)", &r, &g, &b, &a);
#else
  sscanf(colorStr->c_str(), "rgba(%i,%i,%i,%f)", &r, &g, &b, &a);
#endif

  return ImVec4(r / 255.0, g / 255.0, b / 255.0, a);
}

void loadTheme(std::string_view name) {
  toml::table theme =
      toml::parse_file(std::format("./data/themes/{}.toml", name));

  ImGuiStyle& style = ImGui::GetStyle();

  style.Alpha = parseFloat(theme, "alpha", 1);
  style.DisabledAlpha = parseFloat(theme, "disabledAlpha", 0.6);

  style.WindowPadding = parseVec2(theme, "windowPadding", ImVec2(8, 8));

  style.WindowRounding = parseFloat(theme, "windowRounding", 0);
  style.WindowBorderSize = parseFloat(theme, "windowBorderSize", 1);

  style.WindowMinSize = parseVec2(theme, "windowMinSize", ImVec2(32, 32));

  style.WindowTitleAlign = parseVec2(theme, "windowTitleAlign", ImVec2(0, 0.5));

  style.WindowMenuButtonPosition =
      parseDir(theme, "windowMenuButtonPosition", ImGuiDir_Left);

  style.ChildRounding = parseFloat(theme, "childRounding", 0);
  style.ChildBorderSize = parseFloat(theme, "childBorderSize", 1);
  style.PopupRounding = parseFloat(theme, "popupRounding", 0);
  style.PopupBorderSize = parseFloat(theme, "popupBorderSize", 1);

  style.FramePadding = parseVec2(theme, "framePadding", ImVec2(4, 3));

  style.FrameRounding = parseFloat(theme, "frameRounding", 0);
  style.FrameBorderSize = parseFloat(theme, "frameBorderSize", 0);

  style.ItemSpacing = parseVec2(theme, "itemSpacing", ImVec2(8, 4));

  style.ItemInnerSpacing = parseVec2(theme, "itemInnerSpacing", ImVec2(4, 4));

  style.CellPadding = parseVec2(theme, "cellPadding", ImVec2(4, 2));

  style.IndentSpacing = parseFloat(theme, "indentSpacing", 21);
  style.ColumnsMinSpacing = parseFloat(theme, "columnsMinSpacing", 6);
  style.ScrollbarSize = parseFloat(theme, "scrollbarSize", 14);
  style.ScrollbarRounding = parseFloat(theme, "scrollbarRounding", 9);
  style.GrabMinSize = parseFloat(theme, "grabMinSize", 10);
  style.GrabRounding = parseFloat(theme, "grabRounding", 0);
  style.TabRounding = parseFloat(theme, "tabRounding", 4);
  style.TabBorderSize = parseFloat(theme, "tabBorderSize", 0);

  style.ColorButtonPosition =
      parseDir(theme, "colorButtonPosition", ImGuiDir_Right);

  style.ButtonTextAlign = parseVec2(theme, "buttonTextAlign", ImVec2(0.5, 0.5));
  style.SelectableTextAlign =
      parseVec2(theme, "selectableTextAlign", ImVec2(0, 0));

  //

  style.Colors[ImGuiCol_Text] = parseColor(
      theme, "Text", ImVec4(0.8980392f, 0.8980392f, 0.8980392f, 1.0f));
  style.Colors[ImGuiCol_TextDisabled] =
      parseColor(theme, "TextDisabled", ImVec4(0.6f, 0.6f, 0.6f, 1.0f));
  style.Colors[ImGuiCol_WindowBg] =
      parseColor(theme, "WindowBg", ImVec4(0.0f, 0.0f, 0.0f, 0.85f));
  style.Colors[ImGuiCol_ChildBg] =
      parseColor(theme, "ChildBg", ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
  style.Colors[ImGuiCol_PopupBg] = parseColor(
      theme, "PopupBg", ImVec4(0.10980392f, 0.10980392f, 0.13725491f, 0.92f));
  style.Colors[ImGuiCol_Border] = parseColor(
      theme, "Border", ImVec4(0.49803922f, 0.49803922f, 0.49803922f, 0.5f));
  style.Colors[ImGuiCol_BorderShadow] =
      parseColor(theme, "BorderShadow", ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
  style.Colors[ImGuiCol_FrameBg] = parseColor(
      theme, "FrameBg", ImVec4(0.42745098f, 0.42745098f, 0.42745098f, 0.39f));
  style.Colors[ImGuiCol_FrameBgHovered] =
      parseColor(theme, "FrameBgHovered",
                 ImVec4(0.46666667f, 0.46666667f, 0.6862745f, 0.4f));
  style.Colors[ImGuiCol_FrameBgActive] =
      parseColor(theme, "FrameBgActive",
                 ImVec4(0.41960785f, 0.40784314f, 0.6392157f, 0.69f));
  style.Colors[ImGuiCol_TitleBg] = parseColor(
      theme, "TitleBg", ImVec4(0.26666668f, 0.26666668f, 0.5372549f, 0.83f));
  style.Colors[ImGuiCol_TitleBgActive] =
      parseColor(theme, "TitleBgActive",
                 ImVec4(0.31764707f, 0.31764707f, 0.627451f, 0.87f));
  style.Colors[ImGuiCol_TitleBgCollapsed] =
      parseColor(theme, "TitleBgCollapsed", ImVec4(0.4f, 0.4f, 0.8f, 0.2f));
  style.Colors[ImGuiCol_MenuBarBg] =
      parseColor(theme, "MenuBarBg", ImVec4(0.4f, 0.4f, 0.54901963f, 0.8f));
  style.Colors[ImGuiCol_ScrollbarBg] = parseColor(
      theme, "ScrollbarBg", ImVec4(0.2f, 0.24705882f, 0.29803923f, 0.6f));
  style.Colors[ImGuiCol_ScrollbarGrab] =
      parseColor(theme, "ScrollbarGrab", ImVec4(0.4f, 0.4f, 0.8f, 0.3f));
  style.Colors[ImGuiCol_ScrollbarGrabHovered] =
      parseColor(theme, "ScrollbarGrabHovered", ImVec4(0.4f, 0.4f, 0.8f, 0.4f));
  style.Colors[ImGuiCol_ScrollbarGrabActive] =
      parseColor(theme, "ScrollbarGrabActive",
                 ImVec4(0.40784314f, 0.3882353f, 0.8f, 0.6f));
  style.Colors[ImGuiCol_CheckMark] = parseColor(
      theme, "CheckMark", ImVec4(0.8980392f, 0.8980392f, 0.8980392f, 0.5f));
  style.Colors[ImGuiCol_SliderGrab] =
      parseColor(theme, "SliderGrab", ImVec4(1.0f, 1.0f, 1.0f, 0.3f));
  style.Colors[ImGuiCol_SliderGrabActive] = parseColor(
      theme, "SliderGrabActive", ImVec4(0.40784314f, 0.3882353f, 0.8f, 0.6f));
  style.Colors[ImGuiCol_Button] = parseColor(
      theme, "Button", ImVec4(0.34901962f, 0.4f, 0.60784316f, 0.62f));
  style.Colors[ImGuiCol_ButtonHovered] = parseColor(
      theme, "ButtonHovered", ImVec4(0.4f, 0.47843137f, 0.70980394f, 0.79f));
  style.Colors[ImGuiCol_ButtonActive] = parseColor(
      theme, "ButtonActive", ImVec4(0.45882353f, 0.5372549f, 0.8f, 1.0f));
  style.Colors[ImGuiCol_Header] =
      parseColor(theme, "Header", ImVec4(0.4f, 0.4f, 0.8980392f, 0.45f));
  style.Colors[ImGuiCol_HeaderHovered] =
      parseColor(theme, "HeaderHovered",
                 ImVec4(0.44705883f, 0.44705883f, 0.8980392f, 0.8f));
  style.Colors[ImGuiCol_HeaderActive] = parseColor(
      theme, "HeaderActive", ImVec4(0.5294118f, 0.5294118f, 0.8666667f, 0.8f));
  style.Colors[ImGuiCol_Separator] = parseColor(
      theme, "Separator", ImVec4(0.49803922f, 0.49803922f, 0.49803922f, 0.6f));
  style.Colors[ImGuiCol_SeparatorHovered] = parseColor(
      theme, "SeparatorHovered", ImVec4(0.6f, 0.6f, 0.69803923f, 1.0f));
  style.Colors[ImGuiCol_SeparatorActive] =
      parseColor(theme, "SeparatorActive",
                 ImVec4(0.69803923f, 0.69803923f, 0.8980392f, 1.0f));
  style.Colors[ImGuiCol_ResizeGrip] =
      parseColor(theme, "ResizeGrip", ImVec4(1.0f, 1.0f, 1.0f, 0.1f));
  style.Colors[ImGuiCol_ResizeGripHovered] = parseColor(
      theme, "ResizeGripHovered", ImVec4(0.7764706f, 0.81960785f, 1.0f, 0.6f));
  style.Colors[ImGuiCol_ResizeGripActive] = parseColor(
      theme, "ResizeGripActive", ImVec4(0.7764706f, 0.81960785f, 1.0f, 0.9f));
  style.Colors[ImGuiCol_Tab] = parseColor(
      theme, "Tab", ImVec4(0.33333334f, 0.33333334f, 0.68235296f, 0.786f));
  style.Colors[ImGuiCol_TabHovered] = parseColor(
      theme, "TabHovered", ImVec4(0.44705883f, 0.44705883f, 0.8980392f, 0.8f));
  style.Colors[ImGuiCol_TabActive] = parseColor(
      theme, "TabActive", ImVec4(0.40392157f, 0.40392157f, 0.7254902f, 0.842f));
  style.Colors[ImGuiCol_TabUnfocused] =
      parseColor(theme, "TabUnfocused",
                 ImVec4(0.28235295f, 0.28235295f, 0.5686275f, 0.8212f));
  style.Colors[ImGuiCol_TabUnfocusedActive] =
      parseColor(theme, "TabUnfocusedActive",
                 ImVec4(0.34901962f, 0.34901962f, 0.6509804f, 0.8372f));
  style.Colors[ImGuiCol_PlotLines] =
      parseColor(theme, "PlotLines", ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
  style.Colors[ImGuiCol_PlotLinesHovered] = parseColor(
      theme, "PlotLinesHovered", ImVec4(0.8980392f, 0.69803923f, 0.0f, 1.0f));
  style.Colors[ImGuiCol_PlotHistogram] = parseColor(
      theme, "PlotHistogram", ImVec4(0.8980392f, 0.69803923f, 0.0f, 1.0f));
  style.Colors[ImGuiCol_PlotHistogramHovered] =
      parseColor(theme, "PlotHistogramHovered", ImVec4(1.0f, 0.6f, 0.0f, 1.0f));
  style.Colors[ImGuiCol_TableHeaderBg] =
      parseColor(theme, "TableHeaderBg",
                 ImVec4(0.26666668f, 0.26666668f, 0.3764706f, 1.0f));
  style.Colors[ImGuiCol_TableBorderStrong] =
      parseColor(theme, "TableBorderStrong",
                 ImVec4(0.30980393f, 0.30980393f, 0.44705883f, 1.0f));
  style.Colors[ImGuiCol_TableBorderLight] =
      parseColor(theme, "TableBorderLight",
                 ImVec4(0.25882354f, 0.25882354f, 0.2784314f, 1.0f));
  style.Colors[ImGuiCol_TableRowBg] =
      parseColor(theme, "TableRowBg", ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
  style.Colors[ImGuiCol_TableRowBgAlt] =
      parseColor(theme, "TableRowBgAlt", ImVec4(1.0f, 1.0f, 1.0f, 0.07f));
  style.Colors[ImGuiCol_TextSelectedBg] =
      parseColor(theme, "TextSelectedBg", ImVec4(0.0f, 0.0f, 1.0f, 0.35f));
  style.Colors[ImGuiCol_DragDropTarget] =
      parseColor(theme, "DragDropTarget", ImVec4(1.0f, 1.0f, 0.0f, 0.9f));
  style.Colors[ImGuiCol_NavHighlight] =
      parseColor(theme, "NavHighlight",
                 ImVec4(0.44705883f, 0.44705883f, 0.8980392f, 0.8f));
  style.Colors[ImGuiCol_NavWindowingHighlight] = parseColor(
      theme, "NavWindowingHighlight", ImVec4(1.0f, 1.0f, 1.0f, 0.7f));
  style.Colors[ImGuiCol_NavWindowingDimBg] =
      parseColor(theme, "NavWindowingDimBg", ImVec4(0.8f, 0.8f, 0.8f, 0.2f));
  style.Colors[ImGuiCol_ModalWindowDimBg] =
      parseColor(theme, "ModalWindowDimBg", ImVec4(0.2f, 0.2f, 0.2f, 0.35f));
}