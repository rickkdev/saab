#include "Renderer.hpp"
#include "Texture.hpp"
#include <glad/gl.h>
#include <cmath>
#include <iostream>

namespace saab {

Renderer::Renderer() = default;

Renderer::~Renderer() = default;

bool Renderer::init(i32 windowWidth, i32 windowHeight) {
    m_viewportSize = Vec2i(windowWidth, windowHeight);

    // Initialize camera
    m_camera.setViewportSize(static_cast<f32>(windowWidth), static_cast<f32>(windowHeight));

    // Initialize sprite renderer
    if (!m_spriteRenderer.init()) {
        std::cerr << "Failed to initialize SpriteRenderer\n";
        return false;
    }

    std::cout << "Renderer initialized (" << windowWidth << "x" << windowHeight << ")\n";
    return true;
}

void Renderer::onWindowResize(i32 width, i32 height) {
    m_viewportSize = Vec2i(width, height);
    glViewport(0, 0, width, height);
    m_camera.setViewportSize(static_cast<f32>(width), static_cast<f32>(height));
}

void Renderer::beginFrame() {
    m_frameStarted = true;
    m_spriteRenderer.begin(m_camera);
}

void Renderer::endFrame() {
    m_spriteRenderer.end();
    m_frameStarted = false;
}

void Renderer::drawSprite(
    const Texture& texture,
    Vec2 position,
    Vec2 size,
    Vec4 uvRect,
    Vec4 color,
    f32 rotation,
    Vec2 origin,
    i32 layer
) {
    if (!m_frameStarted) {
        beginFrame();
    }
    m_spriteRenderer.drawSprite(texture, position, size, uvRect, color, rotation, origin, layer);
}

void Renderer::drawQuad(
    Vec2 position,
    Vec2 size,
    Vec4 color,
    f32 rotation,
    Vec2 origin,
    i32 layer
) {
    if (!m_frameStarted) {
        beginFrame();
    }
    m_spriteRenderer.drawQuad(position, size, color, rotation, origin, layer);
}

void Renderer::drawLine(Vec2 start, Vec2 end, Vec4 color, f32 thickness) {
    if (!m_frameStarted) {
        beginFrame();
    }
    m_spriteRenderer.drawLine(start, end, color, thickness);
}

void Renderer::drawRect(Vec2 position, Vec2 size, Vec4 color, f32 thickness) {
    if (!m_frameStarted) {
        beginFrame();
    }
    m_spriteRenderer.drawRectOutline(position, size, color, thickness);
}

void Renderer::drawCircle(Vec2 center, f32 radius, Vec4 color, i32 segments) {
    if (!m_frameStarted) {
        beginFrame();
    }

    constexpr f32 PI = 3.14159265358979323846f;
    f32 angleStep = 2.0f * PI / static_cast<f32>(segments);

    Vec2 prevPoint = center + Vec2(radius, 0.0f);

    for (i32 i = 1; i <= segments; ++i) {
        f32 angle = angleStep * static_cast<f32>(i);
        Vec2 point = center + Vec2(std::cos(angle), std::sin(angle)) * radius;
        m_spriteRenderer.drawLine(prevPoint, point, color, 1.0f);
        prevPoint = point;
    }
}

} // namespace saab
