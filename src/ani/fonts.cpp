/*
 * Copyright (c) 2026 Mahadi Bin Iqbal
 * islammdmahadi943@gmail.com
 * MIT License
 */

#include "ani/internal.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include <unistd.h>

#include "imgui_notify.h"

namespace ani {

static float uiScale() {
    float base = static_cast<float>(std::min(g_display.width, g_display.height)) / 1080.0f;
    return std::clamp(base, 0.55f, 4.0f);
}

void applyTheme() {
    ImGui::StyleColorsDark();
    ImGuiStyle &style = ImGui::GetStyle();
    float scale = uiScale() * 2.35f;

    style.WindowRounding = 10.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.PopupRounding = 8.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 6.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowTitleAlign = ImVec2(0.02f, 0.5f);
    style.ScaleAllSizes(scale);
    style.TouchExtraPadding = ImVec2(0.0f, 0.0f);

    ImVec4 *colors = style.Colors;
    colors[ImGuiCol_WindowBg] = ImVec4(0.015f, 0.025f, 0.050f, 0.97f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.025f, 0.040f, 0.075f, 0.94f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.025f, 0.040f, 0.075f, 0.99f);
    colors[ImGuiCol_Border] = ImVec4(0.10f, 0.28f, 0.50f, 0.78f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.065f, 0.090f, 0.155f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.075f, 0.180f, 0.300f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.050f, 0.260f, 0.440f, 1.00f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.018f, 0.035f, 0.075f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.025f, 0.075f, 0.145f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.045f, 0.100f, 0.185f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.055f, 0.250f, 0.425f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.035f, 0.390f, 0.680f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.035f, 0.155f, 0.280f, 1.00f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.045f, 0.250f, 0.430f, 1.00f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.035f, 0.390f, 0.650f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.20f, 0.72f, 1.00f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.12f, 0.58f, 0.98f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.78f, 1.00f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.10f, 0.28f, 0.48f, 0.72f);
    colors[ImGuiCol_Text] = ImVec4(0.90f, 0.94f, 1.00f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.48f, 0.58f, 0.72f, 1.00f);
}

static const char *findSystemFont() {
    static const char *candidates[] = {
        "/system/fonts/NotoSans-Regular.ttf",
        "/system/fonts/Roboto-Regular.ttf",
        "/system/fonts/DroidSans.ttf",
        "/system/fonts/NotoSansCJK-Regular.ttc",
        "/system/fonts/NotoSerifCJK-Regular.ttc",
        "/system/fonts/NotoSansSymbols-Regular.ttf"
    };
    for (const char *path : candidates) {
        if (access(path, R_OK) == 0) {
            return path;
        }
    }
    return nullptr;
}

void initFonts() {
    ImGuiIO &io = ImGui::GetIO();
#ifdef ANI_FEATURE_FONT
    font::resetFontCache();
#endif
    io.Fonts->Clear();

    float scale = uiScale();
    float font_size = std::max(24.0f, 30.0f * scale);

    ImFontConfig config;
    config.OversampleH = 2;
    config.OversampleV = 2;
    config.PixelSnapH = true;

    const char *font_path = findSystemFont();
    ImFont *font = nullptr;
    if (font_path) {
        font = io.Fonts->AddFontFromFileTTF(font_path, font_size, &config, io.Fonts->GetGlyphRangesDefault());
    }
    if (!font) {
        font = io.Fonts->AddFontDefault();
        ani::logMessage("font: default @ %.1f", font_size);
    } else {
        ani::logMessage("font: %s @ %.1f", font_path, font_size);
    }
    io.FontDefault = font;

    ImGui::MergeIconsWithLatestFont(font_size, false);
}

}
