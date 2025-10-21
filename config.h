#pragma once
#include "includes.h"

namespace RAGEConfig {
    struct VisualSettings {
        bool enable_esp = true;
        bool show_boxes = true;
        bool show_skeletons = true;
        bool show_lines = true;
        bool show_distance = true;
        bool show_health = true;
        bool show_names = true;
        bool show_head_dots = true;
        bool team_check = true;
        bool visibility_check = true;
        
        float max_distance = 1000.0f;
        float line_thickness = 1.0f;
        
        ImColor enemy_color = ImColor(255, 50, 50, 255);
        ImColor team_color = ImColor(50, 255, 50, 255);
        ImColor visible_color = ImColor(255, 255, 255, 255);
    };

    struct AimbotSettings {
        bool enable_aimbot = false;
        bool smooth_aim = true;
        bool visibility_check = true;
        bool magic_bullet = false;
        
        int aim_key = VK_RBUTTON;
        float fov = 100.0f;
        float smooth_factor = 2.0f;
        float max_distance = 500.0f;
        
        std::vector<int> bone_priorities = { 
            eAnimBoneTag::BONETAG_HEAD,
            eAnimBoneTag::BONETAG_SPINE1,
            eAnimBoneTag::BONETAG_PELVIS 
        };
    };

    struct MenuSettings {
        bool show_menu = true;
        int toggle_key = VK_INSERT;
        ImVec2 menu_position = ImVec2(50, 50);
        ImVec2 menu_size = ImVec2(600, 400);
    };
}

class ConfigManager {
private:
    static std::string config_path;
    
public:
    static RAGEConfig::VisualSettings visual;
    static RAGEConfig::AimbotSettings aimbot;
    static RAGEConfig::MenuSettings menu;
    
    static bool LoadConfig();
    static bool SaveConfig();
    static void CreateDefaultConfig();
    static void ResetToDefault();
};