#pragma once
#include "includes.h"

class RAGEESP {
private:
    std::shared_ptr<RAGECore> core;
    
public:
    static RAGEESP* get_instance();
    void initialize(std::shared_ptr<RAGECore> core_ptr);
    void render();
    
private:
    void render_players();
    void render_vehicles();
    void render_objects();
    
    void draw_player_box(const RAGEEntity& player, const Vector3& screen_pos);
    void draw_player_skeleton(const RAGEEntity& player);
    void draw_player_info(const RAGEEntity& player, const Vector3& screen_pos);
    void draw_health_bar(const Vector3& screen_pos, float health, float max_health);
    void draw_distance_text(const Vector3& screen_pos, float distance);
    
    ImColor get_entity_color(const RAGEEntity& entity);
    bool should_render_entity(const RAGEEntity& entity);
};