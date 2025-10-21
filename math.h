#pragma once
#include "vector.h"

namespace RAGEMath {
    constexpr float PI = 3.14159265358979323846f;
    
    inline float Deg2Rad(float degrees) {
        return degrees * PI / 180.0f;
    }
    
    inline float Rad2Deg(float radians) {
        return radians * 180.0f / PI;
    }
    
    inline Vector3 ClampAngles(Vector3 angles) {
        while (angles.x > 89.0f) angles.x -= 180.f;
        while (angles.x < -89.0f) angles.x += 180.f;
        while (angles.y > 180.f) angles.y -= 360.f;
        while (angles.y < -180.f) angles.y += 360.f;
        
        angles.z = 0;
        return angles;
    }
    
    inline Vector3 CalculateAngle(const Vector3& source, const Vector3& destination) {
        Vector3 direction = destination - source;
        float length = direction.Distance(Vector3(0, 0, 0));
        
        Vector3 angles;
        angles.x = -Rad2Deg(asin(direction.z / length));
        angles.y = Rad2Deg(atan2(direction.y, direction.x));
        angles.z = 0.0f;
        
        return ClampAngles(angles);
    }
    
    inline Vector3 SmoothAngle(const Vector3& current, const Vector3& target, float smoothness) {
        Vector3 delta = target - current;
        delta = ClampAngles(delta);
        
        return current + delta / smoothness;
    }
}