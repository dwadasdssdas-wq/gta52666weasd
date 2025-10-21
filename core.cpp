#include "core.h"

RAGECore* RAGECore::get_instance() {
    static RAGECore instance;
    return &instance;
}

bool RAGECore::initialize() {
    driver = std::make_unique<zenith::communicate_t>();
    
    // Поиск базовых адресов RAGE MP
    camera_ptr = driver->read<uintptr_t>(RAGEAddresses::CAMERA_PTR);
    if (!camera_ptr) return false;
    
    return true;
}

void RAGECore::update_entities() {
    entities.clear();
    
    uintptr_t ped_manager = driver->read<uintptr_t>(RAGEAddresses::WORLD_PED_MANAGER);
    if (!ped_manager) return;
    
    // Чтение массива педов (структура RAGE MP)
    uintptr_t ped_list = driver->read<uintptr_t>(ped_manager + 0x100);
    int ped_count = driver->read<int>(ped_manager + 0x108);
    
    ped_count = std::min(ped_count, 1024); // Ограничение для безопасности
    
    for (int i = 0; i < ped_count; i++) {
        uintptr_t ped_ptr = driver->read<uintptr_t>(ped_list + (i * 0x8));
        if (!ped_ptr) continue;
        
        RAGEEntity entity;
        entity.address = ped_ptr;
        entity.position = driver->read<Vector3>(ped_ptr + 0x90);
        entity.health = driver->read<float>(ped_ptr + 0x280);
        entity.max_health = driver->read<float>(ped_ptr + 0x284);
        entity.ped_type = driver->read<int>(ped_ptr + 0x28C);
        entity.model_hash = driver->read<uint32_t>(ped_ptr + 0x18);
        entity.is_dead = entity.health <= 0;
        entity.is_in_vehicle = driver->read<uintptr_t>(ped_ptr + 0xD30) != 0;
        
        entities.push_back(entity);
    }
}

bool RAGECore::world_to_screen(const Vector3& world_pos, Vector3& screen_pos) {
    Matrix4x4 matrix = get_view_matrix();
    
    // Стандартная матричная трансформация
    Vector3 trans_vec = Vector3(matrix._14, matrix._24, matrix._34);
    Vector3 right_vec = Vector3(matrix._11, matrix._21, matrix._31);
    Vector3 up_vec = Vector3(matrix._12, matrix._22, matrix._32);
    
    float w = trans_vec.Dot(world_pos) + matrix._44;
    if (w < 0.1f) return false;
    
    float x = right_vec.Dot(world_pos) + matrix._41;
    float y = up_vec.Dot(world_pos) + matrix._42;
    
    screen_pos.x = (1920 / 2) * (1.0f + x / w);
    screen_pos.y = (1080 / 2) * (1.0f - y / w);
    
    return true;
}