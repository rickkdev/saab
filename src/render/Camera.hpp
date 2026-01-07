#pragma once

#include "core/Types.hpp"

namespace saab {

class Camera {
public:
    Camera() = default;
    Camera(f32 width, f32 height);

    // Set viewport size
    void setViewportSize(f32 width, f32 height);

    // Position
    void setPosition(Vec2 position);
    Vec2 getPosition() const { return m_position; }

    // Target following with smoothing
    void setTarget(Vec2 target);
    void followTarget(f32 dt, f32 smoothness = 5.0f);

    // Zoom
    void setZoom(f32 zoom);
    f32 getZoom() const { return m_zoom; }

    // Screen shake
    void shake(f32 intensity, f32 duration);
    void updateShake(f32 dt);

    // Matrix getters
    Mat4 getViewMatrix() const;
    Mat4 getProjectionMatrix() const;
    Mat4 getViewProjectionMatrix() const;

    // Coordinate conversion
    Vec2 screenToWorld(Vec2 screenPos) const;
    Vec2 worldToScreen(Vec2 worldPos) const;

    // Bounds
    void setBounds(Vec2 min, Vec2 max);
    void clearBounds();

private:
    void clampToBounds();

private:
    Vec2 m_position{0.0f, 0.0f};
    Vec2 m_target{0.0f, 0.0f};
    f32 m_zoom = 1.0f;

    f32 m_viewportWidth = 1280.0f;
    f32 m_viewportHeight = 720.0f;

    // Screen shake
    Vec2 m_shakeOffset{0.0f, 0.0f};
    f32 m_shakeIntensity = 0.0f;
    f32 m_shakeDuration = 0.0f;
    f32 m_shakeTimer = 0.0f;

    // Bounds
    bool m_hasBounds = false;
    Vec2 m_boundsMin{0.0f, 0.0f};
    Vec2 m_boundsMax{0.0f, 0.0f};
};

} // namespace saab
