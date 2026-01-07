#pragma once

#include "core/Types.hpp"
#include "Camera.hpp"
#include "SpriteRenderer.hpp"
#include <memory>

namespace saab {

class Texture;

class Renderer {
public:
    Renderer();
    ~Renderer();

    // Initialize rendering subsystems
    bool init(i32 windowWidth, i32 windowHeight);

    // Handle window resize
    void onWindowResize(i32 width, i32 height);

    // Begin/end frame
    void beginFrame();
    void endFrame();

    // Camera access
    Camera& getCamera() { return m_camera; }
    const Camera& getCamera() const { return m_camera; }

    // Sprite rendering (delegates to SpriteRenderer)
    void drawSprite(
        const Texture& texture,
        Vec2 position,
        Vec2 size,
        Vec4 uvRect = Vec4(0.0f, 0.0f, 1.0f, 1.0f),
        Vec4 color = Vec4(1.0f),
        f32 rotation = 0.0f,
        Vec2 origin = Vec2(0.5f, 0.5f),
        i32 layer = 0
    );

    // Draw colored quad
    void drawQuad(
        Vec2 position,
        Vec2 size,
        Vec4 color = Vec4(1.0f),
        f32 rotation = 0.0f,
        Vec2 origin = Vec2(0.5f, 0.5f),
        i32 layer = 0
    );

    // Debug drawing
    void drawLine(Vec2 start, Vec2 end, Vec4 color = Vec4(1.0f), f32 thickness = 1.0f);
    void drawRect(Vec2 position, Vec2 size, Vec4 color = Vec4(1.0f), f32 thickness = 1.0f);
    void drawCircle(Vec2 center, f32 radius, Vec4 color = Vec4(1.0f), i32 segments = 32);

    // Statistics
    i32 getDrawCalls() const { return m_spriteRenderer.getDrawCalls(); }
    i32 getSpriteCount() const { return m_spriteRenderer.getSpriteCount(); }

    // Viewport
    Vec2i getViewportSize() const { return m_viewportSize; }

private:
    Camera m_camera;
    SpriteRenderer m_spriteRenderer;
    Vec2i m_viewportSize;

    bool m_frameStarted = false;
};

} // namespace saab
