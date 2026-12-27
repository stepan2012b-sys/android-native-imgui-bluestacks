/*
 * Copyright (c) 2026 Mahadi Bin Iqbal
 * islammdmahadi943@gmail.com
 * MIT License
 */

#include <cstdio>
#include <algorithm>
#include <string>

#include "ani/ui.h"
#include "ani/config.h"

static bool s_touch_through = false;
static bool s_block_ss = false;
static bool s_debug = false;
static char s_password[64] = "";
static char s_name[96] = "player";
static float s_speed = 1.0f;
static bool s_enabled = true;
static bool s_box_enabled = false;
static bool s_collapsed = false;
static int s_active_page = 0;

static void sectionTitle(const char *label) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.82f, 1.0f, 1.0f));
    ImGui::TextUnformatted(label);
    ImGui::PopStyleColor();
    ImGui::Separator();
    ImGui::Spacing();
}

static void labeledInput(const char *label, char *value, size_t value_size) {
    const float width = ImGui::GetContentRegionAvail().x;
    ImGui::SetNextItemWidth(std::max(120.0f, width * 0.64f));
    ImGui::InputText(("##" + std::string(label)).c_str(), value, value_size);
    ImGui::SameLine();
    ImGui::TextUnformatted(label);
}

static bool beginSection(const char *id, float height) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.035f, 0.055f, 0.09f, 0.92f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.12f, 0.30f, 0.52f, 0.72f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 12.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
    bool visible = ImGui::BeginChild(id, ImVec2(0.0f, height), ImGuiChildFlags_Borders);
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(2);
    return visible;
}

static void endSection() {
    ImGui::EndChild();
    ImGui::Spacing();
}

static bool sidebarButton(const char *icon, const char *label, int page, float width) {
    const bool active = s_active_page == page;
    if (active) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.04f, 0.38f, 0.76f, 0.90f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.06f, 0.48f, 0.92f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.12f, 0.65f, 1.0f, 1.0f));
    } else {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.04f, 0.07f, 0.13f, 0.45f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.08f, 0.18f, 0.30f, 0.90f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.10f, 0.28f, 0.48f, 1.0f));
    }
    bool clicked = ImGui::Button((std::string(icon) + "\n" + label).c_str(),
                                 ImVec2(width, 74.0f));
    ImGui::PopStyleColor(3);

    if (active) {
        ImVec2 min = ImGui::GetItemRectMin();
        ImVec2 max = ImGui::GetItemRectMax();
        ImGui::GetWindowDrawList()->AddRect(
            min, max, IM_COL32(45, 174, 255, 230), 10.0f, 0, 2.0f);
    }
    if (clicked) {
        s_active_page = page;
    }
    return clicked;
}

void ui_main() {
    ImGuiIO &io = ImGui::GetIO();
    const float window_width = std::min(660.0f, std::max(300.0f, io.DisplaySize.x - 32.0f));
    const float window_height = std::min(830.0f, std::max(260.0f, io.DisplaySize.y - 32.0f));
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f),
                            ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(window_width, window_height), ImGuiCond_FirstUseEver);

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.018f, 0.030f, 0.055f, 0.97f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.10f, 0.34f, 0.64f, 0.95f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 18.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 10.0f));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar |
                                   ImGuiWindowFlags_NoResize |
                                   ImGuiWindowFlags_NoCollapse;
    if (!ImGui::Begin("android-native-imgui", nullptr, flags)) {
        ImGui::End();
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
        return;
    }

    const ImVec2 window_pos = ImGui::GetWindowPos();
    const ImVec2 window_size = ImGui::GetWindowSize();
    ImDrawList *draw = ImGui::GetWindowDrawList();
    draw->AddRectFilled(
        window_pos, ImVec2(window_pos.x + window_size.x, window_pos.y + 56.0f),
        IM_COL32(5, 13, 28, 255), 16.0f, ImDrawFlags_RoundCornersTop);
    draw->AddLine(ImVec2(window_pos.x + 1.0f, window_pos.y + 56.0f),
                  ImVec2(window_pos.x + window_size.x - 1.0f, window_pos.y + 56.0f),
                  IM_COL32(25, 83, 145, 230), 1.0f);
    draw->AddText(ImVec2(window_pos.x + 20.0f, window_pos.y + 14.0f),
                  IM_COL32(30, 176, 255, 255), "N");
    draw->AddText(ImVec2(window_pos.x + 54.0f, window_pos.y + 15.0f),
                  IM_COL32(226, 239, 255, 255), "android-native-imgui");

    ImGui::SetCursorPos(ImVec2(8.0f, 7.0f));
    ImGui::InvisibleButton("##drag-title", ImVec2(window_size.x - 130.0f, 42.0f));
    if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
        ImGui::SetWindowPos(ImVec2(ImGui::GetWindowPos().x + io.MouseDelta.x,
                                   ImGui::GetWindowPos().y + io.MouseDelta.y));
    }
    ImGui::SetCursorPos(ImVec2(window_size.x - 105.0f, 8.0f));
    if (ImGui::Button(s_collapsed ? "+" : "−", ImVec2(38.0f, 38.0f))) {
        s_collapsed = !s_collapsed;
    }
    ImGui::SameLine(0.0f, 4.0f);
    if (ImGui::Button("×", ImVec2(38.0f, 38.0f))) {
        ani::requestExit();
    }

    if (!s_collapsed) {
        ImGui::SetCursorPos(ImVec2(8.0f, 64.0f));
        const float body_height = window_size.y - 74.0f;
        const float sidebar_width = std::clamp(window_size.x * 0.17f, 72.0f, 104.0f);
        if (ImGui::BeginChild("##sidebar", ImVec2(sidebar_width, body_height),
                              ImGuiChildFlags_Borders)) {
            ImGui::Spacing();
            sidebarButton("ESP", "Esp", 0, sidebar_width - 18.0f);
            ImGui::Spacing();
            sidebarButton("SET", "Setting", 1, sidebar_width - 18.0f);
        }
        ImGui::EndChild();
        ImGui::SameLine(0.0f, 8.0f);

        const float content_width = window_size.x - sidebar_width - 32.0f;
        if (ImGui::BeginChild("##page", ImVec2(content_width, body_height),
                              ImGuiChildFlags_Borders)) {
            ImGui::Spacing();
            if (s_active_page == 0) {
                if (beginSection("##esp-card", 132.0f)) {
                    sectionTitle("◇  Esp");
                    ImGui::Toggle("Box", &s_box_enabled);
                    ImGui::TextDisabled("Interface preview only — no game interaction");
                }
                endSection();
            } else {
                if (beginSection("##helpers-card", 220.0f)) {
                    sectionTitle("⚙  Built-in helpers");
                    if (ImGui::Toggle("Touch through", &s_touch_through)) {
                        setTouchThrough(s_touch_through);
                        notify(s_touch_through ? "Touches pass through the menu"
                                               : "Menu touches are captured", 0);
                    }
                    if (ImGui::Toggle("Block screenshot", &s_block_ss)) {
                        blockSS(s_block_ss);
                        notify(s_block_ss ? "Screenshot blocking on"
                                           : "Screenshot blocking off", 0);
                    }
                    if (ImGui::Toggle("Terminal log", &s_debug)) {
                        debug(s_debug);
                    }
                }
                endSection();

                if (beginSection("##widgets-card", 225.0f)) {
                    sectionTitle("◇  Widgets");
                    labeledInput("Name", s_name, sizeof(s_name));
                    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.64f);
                    ImGui::SliderFloat("##speed", &s_speed, 0.0f, 10.0f, "%.2f");
                    ImGui::SameLine();
                    ImGui::TextUnformatted("Speed");
                    ImGui::Toggle("Enabled", &s_enabled);
                    if (ImGui::Button("Info toast")) notify("This is an info toast", 3);
                    ImGui::SameLine();
                    if (ImGui::Button("Warning toast")) notify("This is a warning toast", 1);
                    ImGui::SameLine();
                    if (ImGui::Button("Error toast")) notify("This is an error toast", 2);
                }
                endSection();

                if (beginSection("##config-card", 245.0f)) {
                    sectionTitle("⚒  Config");
                    labeledInput("Config password", s_password, sizeof(s_password));
                    const char *config_password = s_password[0] ? s_password : nullptr;
                    if (ImGui::Button("Save config")) {
                        nlohmann::json data;
                        data["name"] = s_name;
                        data["speed"] = s_speed;
                        data["enabled"] = s_enabled;
                        data["touch_through"] = s_touch_through;
                        saveConfig(data, configPath(), config_password);
                        notify("Config saved", 0);
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Load config")) {
                        nlohmann::json data = loadConfig(config_password, configPath());
                        if (data.is_object() && !data.empty()) {
                            std::string name = data.value("name", std::string("player"));
                            std::snprintf(s_name, sizeof(s_name), "%s", name.c_str());
                            s_speed = data.value("speed", 1.0f);
                            s_enabled = data.value("enabled", true);
                            s_touch_through = data.value("touch_through", false);
                            setTouchThrough(s_touch_through);
                            notify("Config loaded", 0);
                        } else {
                            notify("No config found", 1);
                        }
                    }
                    ImGui::TextDisabled("%s", configPath().c_str());
                }
                endSection();

                if (beginSection("##memory-card", 130.0f)) {
                    sectionTitle("⚙  Memory");
                    if (ImGui::Button("Test patchWithAsm (no-op)")) {
                        notify("patchWithAsm is available", 3);
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Exit")) {
                        ani::requestExit();
                    }
                }
                endSection();
            }
        }
        ImGui::EndChild();
    }

    ImGui::End();
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor(2);
}
