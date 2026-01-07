#include "Camera.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <random>

namespace saab {

Camera::Camera(f32 width, f32 height)
    : m_viewportWidth(width)
    , m_viewportHeight(height)
{
}

void Camera::setViewportSize(f32 width, f32 height) {
    m_viewportWidth = width;
    m_viewportHeight = height;
}

void Camera::setPosition(Vec2 position) {
    m_position = position;
    clampToBounds();
}

void Camera::setTarget(Vec2 target) {
    m_target = target;
}

void Camera::followTarget(f32 dt, f32 smoothness) {
    // Smooth interpolation towards target
    Vec2 diff = m_target - m_position;
    m_position += diff * smoothness * dt;
    clampToBounds();
}

void Camera::setZoom(f32 zoom) {
    m_zoom = glm::clamp(zoom, 0.1f, 10.0f);
}

void Camera::shake(f32 intensity, f32 duration) {
    m_shakeIntensity = intensity;
    m_shakeDuration = duration;
    m_shakeTimer = duration;
}

void Camera::updateShake(f32 dt) {
    if (m_shakeTimer > 0.0f) {
        m_shakeTimer -= dt;

        // Random offset based on intensity
        static std::mt19937 rng(std::random_device{}());
        std::uniform_real_distribution<f32> dist(-1.0f, 1.0f);

        f32 progress = m_shakeTimer / m_shakeDuration;
        f32 currentIntensity = m_shakeIntensity * progress;

        m_shakeOffset.x = dist(rng) * currentIntensity;
        m_shakeOffset.y = dist(rng) * currentIntensity;

        if (m_shakeTimer <= 0.0f) {
            m_shakeOffset = Vec2{0.0f, 0.0f};
        }
    }
}

Mat4 Camera::getViewMatrix() const {
    Vec2 pos = m_position + m_shakeOffset;

    // Center camera on position
    Mat4 view = glm::translate(Mat4(1.0f), Vec3(
        -pos.x + m_viewportWidth / (2.0f * m_zoom),
        -pos.y + m_viewportHeight / (2.0f * m_zoom),
        0.0f
    ));

    return view;
}

Mat4 Camera::getProjectionMatrix() const {
    // Orthographic projection scaled by zoom
    f32 width = m_viewportWidth / m_zoom;
    f32 height = m_viewportHeight / m_zoom;

    return glm::ortho(0.0f, width, height, 0.0f, -1.0f, 1.0f);
}

Mat4 Camera::getViewProjectionMatrix() const {
    return getProjectionMatrix() * getViewMatrix();
}

Vec2 Camera::screenToWorld(Vec2 screenPos) const {
    // Convert screen coordinates to world coordinates
    Vec2 pos = m_position + m_shakeOffset;

    Vec2 worldPos;
    worldPos.x = (screenPos.x / m_zoom) + pos.x - m_viewportWidth / (2.0f * m_zoom);
    worldPos.y = (screenPos.y / m_zoom) + pos.y - m_viewportHeight / (2.0f * m_zoom);

    return worldPos;
}

Vec2 Camera::worldToScreen(Vec2 worldPos) const {
    Vec2 pos = m_position + m_shakeOffset;

    Vec2 screenPos;
    screenPos.x = (worldPos.x - pos.x + m_viewportWidth / (2.0f * m_zoom)) * m_zoom;
    screenPos.y = (worldPos.y - pos.y + m_viewportHeight / (2.0f * m_zoom)) * m_zoom;

    return screenPos;
}

void Camera::setBounds(Vec2 min, Vec2 max) {
    m_hasBounds = true;
    m_boundsMin = min;
    m_boundsMax = max;
    clampToBounds();
}

void Camera::clearBounds() {
    m_hasBounds = false;
}

void Camera::clampToBounds() {
    if (!m_hasBounds) return;

    f32 halfWidth = m_viewportWidth / (2.0f * m_zoom);
    f32 halfHeight = m_viewportHeight / (2.0f * m_zoom);

    m_position.x = glm::clamp(m_position.x, m_boundsMin.x + halfWidth, m_boundsMax.x - halfWidth);
    m_position.y = glm::clamp(m_position.y, m_boundsMin.y + halfHeight, m_boundsMax.y - halfHeight);
}

} // namespace saab
