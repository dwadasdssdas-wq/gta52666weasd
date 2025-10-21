#pragma once
#include "includes.h"

namespace RAGEAddresses {
    constexpr uintptr_t WORLD_PED_MANAGER = 0x24543210;
    constexpr uintptr_t CAMERA_PTR = 0x24543220;
    constexpr uintptr_t VIEW_MATRIX = 0x24543230;
    constexpr uintptr_t LOCAL_PLAYER = 0x24543240;
}

struct RAGEEntity {
    uintptr_t address;
    Vector3 position;
    Vector3 rotation;
    float health;
    float max_health;
    int ped_type;
    uint32_t model_hash;
    bool is_valid;
    bool is_dead;
    bool is_in_vehicle;
};

class RAGECore {
private:
    std::unique_ptr<zenith::communicate_t> driver;
    std::vector<RAGEEntity> entities;
    RAGEEntity local_player;
    uintptr_t camera_ptr;
    Matrix4x4 view_matrix;
    
public:
    static RAGECore* get_instance();
    bool initialize();
    void update_entities();
    void update_local_player();
    void update_view_matrix();
    
    std::vector<RAGEEntity> get_entities() const { return entities; }
    RAGEEntity get_local_player() const { return local_player; }
    Matrix4x4 get_view_matrix() const { return view_matrix; }
    
    Vector3 get_bone_position(const RAGEEntity& entity, int bone_id);
    bool world_to_screen(const Vector3& world_pos, Vector3& screen_pos);
    bool is_entity_visible(const RAGEEntity& entity);
    float get_distance(const Vector3& pos1, const Vector3& pos2);
};