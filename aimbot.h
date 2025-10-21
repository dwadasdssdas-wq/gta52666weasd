#pragma once
#include "includes.h"

class RAGEAimbot {
private:
    std::shared_ptr<RAGECore> core;
    bool target_locked = false;
    uintptr_t current_target = 0;
    Vector3 target_bone_pos;
    
public:
    static RAGEAimbot* get_instance();
    void initialize(std::shared_ptr<RAGECore> core_ptr);
    void update();
    
private:
    bool find_best_target();
    void aim_at_target();
    Vector3 calculate_aim_angle(const Vector3& local_pos, const Vector3& target_pos);
    Vector3 smooth_angle(const Vector3& current_angle, const Vector3& target_angle);
    bool is_target_valid(const RAGEEntity& target);
};