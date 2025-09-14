#include "camera.h"
#include <algorithm>
#include <cmath>

namespace DarkFantasy {

Camera::Camera() : camera_x(0), camera_y(0), target_x(0), target_y(0),
                  screen_width(1280), screen_height(720), follow_speed(5.0f),
                  smooth_factor(0.1f), has_bounds(false),
                  world_min_x(0), world_min_y(0), world_max_x(0), world_max_y(0) {
}

Camera::~Camera() {
}

void Camera::Initialize(float screen_w, float screen_h) {
    screen_width = screen_w;
    screen_height = screen_h;
    Reset();
}

void Camera::Reset() {
    camera_x = 0;
    camera_y = 0;
    target_x = 0;
    target_y = 0;
    has_bounds = false;
}

void Camera::Update(float delta_time) {
    // Smooth camera movement towards target
    if (smooth_factor > 0.0f) {
        // Lerp towards target
        float lerp_factor = std::min(1.0f, follow_speed * delta_time * smooth_factor);
        camera_x = camera_x + (target_x - camera_x) * lerp_factor;
        camera_y = camera_y + (target_y - camera_y) * lerp_factor;
    } else {
        // Direct movement
        float dx = target_x - camera_x;
        float dy = target_y - camera_y;
        float distance = sqrt(dx * dx + dy * dy);
        
        if (distance > 1.0f) {
            float move_distance = follow_speed * delta_time;
            camera_x += (dx / distance) * move_distance;
            camera_y += (dy / distance) * move_distance;
        }
    }
    
    // Apply camera bounds if they exist
    if (has_bounds) {
        float half_screen_w = screen_width / 2.0f;
        float half_screen_h = screen_height / 2.0f;
        
        camera_x = std::max(world_min_x + half_screen_w, 
                           std::min(world_max_x - half_screen_w, camera_x));
        camera_y = std::max(world_min_y + half_screen_h, 
                           std::min(world_max_y - half_screen_h, camera_y));
    }
}

void Camera::SetTarget(float x, float y) {
    target_x = x;
    target_y = y;
}

void Camera::SetPosition(float x, float y) {
    camera_x = x;
    camera_y = y;
    target_x = x;
    target_y = y;
}

void Camera::SetBounds(float min_x, float min_y, float max_x, float max_y) {
    has_bounds = true;
    world_min_x = min_x;
    world_min_y = min_y;
    world_max_x = max_x;
    world_max_y = max_y;
}

void Camera::WorldToScreen(float world_x, float world_y, float& screen_x, float& screen_y) const {
    screen_x = world_x - camera_x + (screen_width / 2.0f);
    screen_y = world_y - camera_y + (screen_height / 2.0f);
}

void Camera::ScreenToWorld(float screen_x, float screen_y, float& world_x, float& world_y) const {
    world_x = screen_x + camera_x - (screen_width / 2.0f);
    world_y = screen_y + camera_y - (screen_height / 2.0f);
}

bool Camera::IsVisible(float world_x, float world_y, float margin) const {
    float screen_x, screen_y;
    WorldToScreen(world_x, world_y, screen_x, screen_y);
    
    return (screen_x >= -margin && screen_x <= screen_width + margin &&
            screen_y >= -margin && screen_y <= screen_height + margin);
}

bool Camera::IsRectVisible(float world_x, float world_y, float width, float height, float margin) const {
    float min_x, min_y, max_x, max_y;
    GetVisibleBounds(min_x, min_y, max_x, max_y);
    
    // Expand visible bounds by margin
    min_x -= margin;
    min_y -= margin;
    max_x += margin;
    max_y += margin;
    
    // Check if rectangles overlap
    return !(world_x + width < min_x || world_x > max_x ||
             world_y + height < min_y || world_y > max_y);
}

void Camera::GetVisibleBounds(float& min_x, float& min_y, float& max_x, float& max_y) const {
    min_x = camera_x - (screen_width / 2.0f);
    min_y = camera_y - (screen_height / 2.0f);
    max_x = camera_x + (screen_width / 2.0f);
    max_y = camera_y + (screen_height / 2.0f);
}

} // namespace DarkFantasy
