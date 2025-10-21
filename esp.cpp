#include "esp.h"

RAGEESP* RAGEESP::get_instance() {
    static RAGEESP instance;
    return &instance;
}

void RAGEESP::render() {
    if (!ConfigManager::visual.enable_esp) return;
    
    auto entities = core->get_entities();
    auto local_player = core->get_local_player();
    
    for (const auto& entity : entities) {
        if (!should_render_entity(entity)) continue;
        
        Vector3 screen_pos;
        if (!core->world_to_screen(entity.position, screen_pos)) continue;
        
        // Рендер разных типов entity
        if (entity.ped_type == 0 || entity.ped_type == 1) { // Игроки
            render_players();
        }
    }
}

void RAGEESP::draw_player_box(const RAGEEntity& player, const Vector3& screen_pos) {
    if (!ConfigManager::visual.show_boxes) return;
    
    float distance = core->get_distance(core->get_local_player().position, player.position);
    float scale = 1000.0f / distance;
    float width = 50.0f * scale;
    float height = 100.0f * scale;
    
    ImVec2 top_left = ImVec2(screen_pos.x - width / 2, screen_pos.y - height);
    ImVec2 bottom_right = ImVec2(screen_pos.x + width / 2, screen_pos.y);
    
    ImColor color = get_entity_color(player);
    ImGui::GetBackgroundDrawList()->AddRect(top_left, bottom_right, color, 0, 0, 2.0f);
}

ImColor RAGEESP::get_entity_color(const RAGEEntity& entity) {
    auto local_player = core->get_local_player();
    
    // Проверка команды
    if (ConfigManager::visual.team_check) {
        // Логика определения команды
    }
    
    // Проверка видимости
    if (ConfigManager::visual.visibility_check && core->is_entity_visible(entity)) {
        return ConfigManager::visual.visible_color;
    }
    
    return ConfigManager::visual.enemy_color;
}