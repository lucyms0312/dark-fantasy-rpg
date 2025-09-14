#pragma once

namespace DarkFantasy {

class Camera {
private:
    float camera_x, camera_y;          // Camera position in world coordinates
    float target_x, target_y;          // Target position (usually player)
    float screen_width, screen_height; // Screen dimensions
    float follow_speed;                // How quickly camera follows target
    float smooth_factor;               // Smoothing for camera movement
    
    // Camera bounds (optional - can be infinite)
    bool has_bounds;
    float world_min_x, world_min_y;
    float world_max_x, world_max_y;
    
public:
    Camera();
    ~Camera();
    
    // Initialization
    void Initialize(float screen_w, float screen_h);
    void Reset();
    
    // Update camera position
    void Update(float delta_time);
    void SetTarget(float x, float y);
    void SetPosition(float x, float y);
    
    // Camera settings
    void SetFollowSpeed(float speed) { follow_speed = speed; }
    void SetSmoothFactor(float factor) { smooth_factor = factor; }
    void SetBounds(float min_x, float min_y, float max_x, float max_y);
    void RemoveBounds() { has_bounds = false; }
    
    // Coordinate conversion
    float GetCameraX() const { return camera_x; }
    float GetCameraY() const { return camera_y; }
    
    // Convert world coordinates to screen coordinates
    void WorldToScreen(float world_x, float world_y, float& screen_x, float& screen_y) const;
    
    // Convert screen coordinates to world coordinates
    void ScreenToWorld(float screen_x, float screen_y, float& world_x, float& world_y) const;
    
    // Check if a world position is visible on screen (with margin)
    bool IsVisible(float world_x, float world_y, float margin = 100.0f) const;
    
    // Check if a rectangular area is visible
    bool IsRectVisible(float world_x, float world_y, float width, float height, float margin = 100.0f) const;
    
    // Get visible world bounds
    void GetVisibleBounds(float& min_x, float& min_y, float& max_x, float& max_y) const;
};

} // namespace DarkFantasy
