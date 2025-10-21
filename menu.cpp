#include "menu.h"
#include "config.h"

RAGEMenu* RAGEMenu::get_instance() {
    static RAGEMenu instance;
    return &instance;
}

void RAGEMenu::render() {
    if (!show_menu) return;

    ImGui::SetNextWindowSize(ConfigManager::menu.menu_size, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ConfigManager::menu.menu_position, ImGuiCond_FirstUseEver);

    if (ImGui::Begin("RAGE MP Menu", &show_menu, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize)) {
        // Сохранение позиции и размера
        ConfigManager::menu.menu_position = ImGui::GetWindowPos();
        ConfigManager::menu.menu_size = ImGui::GetWindowSize();

        // Вкладки
        if (ImGui::BeginTabBar("MainTabs")) {
            if (ImGui::BeginTabItem("Visuals")) {
                render_visual_tab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Aimbot")) {
                render_aimbot_tab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Weapons")) {
                render_weapon_tab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Vehicle")) {
                render_vehicle_tab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Settings")) {
                render_settings_tab();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }

        ImGui::End();
    }
}

void RAGEMenu::render_visual_tab() {
    auto& visual = ConfigManager::visual;

    ImGui::Checkbox("Enable ESP", &visual.enable_esp);
    ImGui::Separator();

    if (visual.enable_esp) {
        ImGui::Checkbox("Player Boxes", &visual.show_boxes);
        ImGui::Checkbox("Player Skeletons", &visual.show_skeletons);
        ImGui::Checkbox("Player Lines", &visual.show_lines);
        ImGui::Checkbox("Player Distance", &visual.show_distance);
        ImGui::Checkbox("Player Health", &visual.show_health);
        ImGui::Checkbox("Player Names", &visual.show_names);
        ImGui::Checkbox("Player Head Dots", &visual.show_head_dots);
        
        ImGui::Separator();
        ImGui::Checkbox("Team Check", &visual.team_check);
        ImGui::Checkbox("Visibility Check", &visual.visibility_check);
        
        ImGui::SliderFloat("Max Distance", &visual.max_distance, 0.0f, 2000.0f, "%.0f m");
        ImGui::SliderFloat("Line Thickness", &visual.line_thickness, 0.5f, 5.0f, "%.1f");

        ImGui::Separator();
        ImGui::Text("Colors");
        color_picker("Enemy Color", visual.enemy_color);
        color_picker("Team Color", visual.team_color);
        color_picker("Visible Color", visual.visible_color);
    }
}

void RAGEMenu::render_aimbot_tab() {
    auto& aimbot = ConfigManager::aimbot;

    ImGui::Checkbox("Enable Aimbot", &aimbot.enable_aimbot);
    ImGui::Separator();

    if (aimbot.enable_aimbot) {
        ImGui::Checkbox("Smooth Aim", &aimbot.smooth_aim);
        ImGui::Checkbox("Visibility Check", &aimbot.visibility_check);
        ImGui::Checkbox("Magic Bullet", &aimbot.magic_bullet);
        
        ImGui::SliderFloat("FOV", &aimbot.fov, 1.0f, 360.0f, "%.0f");
        ImGui::SliderFloat("Smooth Factor", &aimbot.smooth_factor, 1.0f, 10.0f, "%.1f");
        ImGui::SliderFloat("Max Distance", &aimbot.max_distance, 0.0f, 1000.0f, "%.0f m");
        
        hotkey_button("Aim Key", aimbot.aim_key);

        ImGui::Separator();
        ImGui::Text("Bone Priorities");
        
        // Выбор костей для приоритета
        static const char* bone_names[] = {
            "Head", "Chest", "Pelvis", "Left Arm", "Left Hand",
            "Right Arm", "Right Hand", "Left Knee", "Left Foot", 
            "Right Knee", "Right Foot"
        };
        
        for (int i = 0; i < aimbot.bone_priorities.size(); i++) {
            ImGui::PushID(i);
            if (ImGui::BeginCombo("Bone", bone_names[aimbot.bone_priorities[i]])) {
                for (int j = 0; j < 11; j++) {
                    bool is_selected = (aimbot.bone_priorities[i] == j);
                    if (ImGui::Selectable(bone_names[j], is_selected)) {
                        aimbot.bone_priorities[i] = j;
                    }
                    if (is_selected) {
                        ImGui::SetItemDefaultFocus();
                    }
                }
                ImGui::EndCombo();
            }
            ImGui::PopID();
        }
    }
}

void RAGEMenu::render_weapon_tab() {
    ImGui::Text("Weapon Features");
    ImGui::Separator();
    
    static bool no_recoil = false;
    static bool no_spread = false;
    static bool rapid_fire = false;
    static bool infinite_ammo = false;
    
    ImGui::Checkbox("No Recoil", &no_recoil);
    ImGui::Checkbox("No Spread", &no_spread);
    ImGui::Checkbox("Rapid Fire", &rapid_fire);
    ImGui::Checkbox("Infinite Ammo", &infinite_ammo);
    
    ImGui::Separator();
    ImGui::SliderFloat("Damage Multiplier", &weapon_damage_multiplier, 1.0f, 10.0f, "%.1f");
    ImGui::SliderFloat("Range Multiplier", &weapon_range_multiplier, 1.0f, 5.0f, "%.1f");
}

void RAGEMenu::render_vehicle_tab() {
    ImGui::Text("Vehicle Features");
    ImGui::Separator();
    
    static bool god_mode = false;
    static bool infinite_nitro = false;
    static bool instant_brake = false;
    static bool auto_repair = false;
    
    ImGui::Checkbox("God Mode", &god_mode);
    ImGui::Checkbox("Infinite Nitro", &infinite_nitro);
    ImGui::Checkbox("Instant Brake", &instant_brake);
    ImGui::Checkbox("Auto Repair", &auto_repair);
    
    ImGui::Separator();
    ImGui::SliderFloat("Speed Multiplier", &vehicle_speed_multiplier, 1.0f, 10.0f, "%.1f");
}

void RAGEMenu::render_settings_tab() {
    auto& menu_settings = ConfigManager::menu;
    
    ImGui::Checkbox("Show Menu", &menu_settings.show_menu);
    hotkey_button("Toggle Key", menu_settings.toggle_key);
    
    ImGui::Separator();
    if (ImGui::Button("Save Config")) {
        ConfigManager::SaveConfig();
    }
    ImGui::SameLine();
    if (ImGui::Button("Load Config")) {
        ConfigManager::LoadConfig();
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset Config")) {
        ConfigManager::ResetToDefault();
    }
    
    ImGui::Separator();
    render_theme_editor();
}

void RAGEMenu::render_theme_editor() {
    if (ImGui::CollapsingHeader("Theme Editor")) {
        static ImGuiStyle ref_saved_style;
        static bool init = true;
        if (init) {
            ref_saved_style = ImGui::GetStyle();
            init = false;
        }
        
        if (ImGui::Button("Save Reference")) {
            ref_saved_style = ImGui::GetStyle();
        }
        ImGui::SameLine();
        if (ImGui::Button("Revert Reference")) {
            ImGui::GetStyle() = ref_saved_style;
        }
        
        ImGui::Separator();
        
        ImGui::ShowStyleEditor();
    }
}

void RAGEMenu::color_picker(const char* label, ImColor& color) {
    float col[3] = { color.Value.x, color.Value.y, color.Value.z };
    if (ImGui::ColorEdit3(label, col)) {
        color = ImColor(col[0], col[1], col[2], color.Value.w);
    }
}

void RAGEMenu::hotkey_button(const char* label, int& key) {
    static bool waiting_for_key = false;
    static int* current_key = nullptr;
    
    if (waiting_for_key && current_key == &key) {
        ImGui::Button("Press a key...");
        for (int i = 0; i < 256; i++) {
            if (GetAsyncKeyState(i) & 0x8000) {
                key = i;
                waiting_for_key = false;
                current_key = nullptr;
                break;
            }
        }
    } else {
        if (ImGui::Button(label, ImVec2(100, 0))) {
            waiting_for_key = true;
            current_key = &key;
        }
    }
    
    ImGui::SameLine();
    ImGui::Text("%s", waiting_for_key && current_key == &key ? "..." : (key == 0 ? "None" : std::to_string(key).c_str()));
}

void RAGEMenu::toggle() {
    show_menu = !show_menu;
}