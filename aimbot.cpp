#include "aimbot.h"

RAGEAimbot* RAGEAimbot::get_instance() {
    static RAGEAimbot instance;
    return &instance;
}

void RAGEAimbot::update() {
    if (!ConfigManager::aimbot.enable_aimbot) return;
    
    if (!GetAsyncKeyState(ConfigManager::aimbot.aim_key)) {
        target_locked = false;
        current_target = 0;
        return;
    }
    
    if (!target_locked) {
        if (find_best_target()) {
            target_locked = true;
        }
    }
    
    if (target_locked) {
        aim_at_target();
    }
}

bool RAGEAimbot::find_best_target() {
    auto entities = core->get_entities();
    auto local_player = core->get_local_player();
    
    float best_fov = ConfigManager::aimbot.fov;
    uintptr_t best_target = 0;
    Vector3 best_bone_pos;
    
    for (const auto& entity : entities) {
        if (!is_target_valid(entity)) continue;
        
        // Перебор приоритетных костей
        for (int bone_id : ConfigManager::aimbot.bone_priorities) {
            Vector3 bone_pos = core->get_bone_position(entity, bone_id);
            Vector3 screen_pos;
            
            if (!core->world_to_screen(bone_pos, screen_pos)) continue;
            
            // Расчет FOV
            Vector2 screen_center = Vector2(1920 / 2, 1080 / 2);
            Vector2 target_screen = Vector2(screen_pos.x, screen_pos.y);
            float fov = screen_center.Distance(target_screen);
            
            if (fov < best_fov) {
                best_fov = fov;
                best_target = entity.address;
                best_bone_pos = bone_pos;
            }
        }
    }
    
    if (best_target) {
        current_target = best_target;
        target_bone_pos = best_bone_pos;
        return true;
    }
    
    return false;
}