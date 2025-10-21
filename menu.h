#pragma once
#include "includes.h"

class RAGEMenu {
private:
    bool show_menu = true;
    int current_tab = 0;
    
public:
    static RAGEMenu* get_instance();
    void render();
    void toggle();
    bool is_visible() const { return show_menu; }
    
private:
    void render_visual_tab();
    void render_aimbot_tab();
    void render_settings_tab();
    void render_theme_editor();
    
    void color_picker(const char* label, ImColor& color);
    void hotkey_button(const char* label, int& key);
};