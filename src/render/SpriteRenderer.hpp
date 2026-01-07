#pragma once

#include "core/Types.hpp"
#include "Shader.hpp"
#include <vector>

namespace saab {

class Camera;
class Texture;

// Vertex data for sprite rendering
struct SpriteVertex {
    Vec2 position;
    Vec2 texCoord;
    Vec4 color;
};

// Batch of sprites to render together
struct SpriteBatch {
    std::vector<SpriteVertex> vertices;
    std::vector<u32> indices;
    const Texture* texture = nullptr;
    i32 layer = 0;
};

class SpriteRenderer {
public:
    SpriteRenderer();
    ~SpriteRenderer();

    // Initialize renderer resources
    bool init();

    // Begin/end frame
    void begin(const Camera& camera);
    void end();

    // Draw a textured sprite
    void drawSprite(
        const Texture& texture,
        Vec2 position,
        Vec2 size,
        Vec4 uvRect = Vec4(0.0f, 0.0f, 1.0f, 1.0f),  // x, y, width, height in UV space
        Vec4 color = Vec4(1.0f),
        f32 rotation = 0.0f,
        Vec2 origin = Vec2(0.5f, 0.5f),  // Normalized origin (0.5, 0.5 = center)
        i32 layer = 0
    );

    // Draw a colored quad (no texture)
    void drawQuad(
        Vec2 position,
        Vec2 size,
        Vec4 color = Vec4(1.0f),
        f32 rotation = 0.0f,
        Vec2 origin = Vec2(0.5f, 0.5f),
        i32 layer = 0
    );

    // Draw a line
    void drawLine(Vec2 start, Vec2 end, Vec4 color = Vec4(1.0f), f32 thickness = 1.0f);

    // Draw a rectangle outline
    void drawRectOutline(Vec2 position, Vec2 size, Vec4 color = Vec4(1.0f), f32 thickness = 1.0f);

    // Flush all batched sprites
    void flush();

    // Statistics
    i32 getDrawCalls() const { return m_drawCalls; }
    i32 getSpriteCount() const { return m_spriteCount; }

private:
    void flushBatch(SpriteBatch& batch);
    void addQuadToBatch(SpriteBatch& batch, const SpriteVertex* vertices);

private:
    Shader m_spriteShader;
    Shader m_colorShader;

    u32 m_vao = 0;
    u32 m_vbo = 0;
    u32 m_ebo = 0;

    // White pixel texture for colored quads
    u32 m_whiteTexture = 0;

    // Current view-projection matrix
    Mat4 m_viewProjection;

    // Batches (one per texture per layer)
    std::vector<SpriteBatch> m_batches;

    // Current batch for non-textured primitives
    SpriteBatch m_colorBatch;

    // Stats
    i32 m_drawCalls = 0;
    i32 m_spriteCount = 0;

    static constexpr size_t MAX_BATCH_SIZE = 10000;
};

} // namespace saab
