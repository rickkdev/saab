#include "SpriteRenderer.hpp"
#include "Camera.hpp"
#include "Texture.hpp"
#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

namespace saab {

// Embedded shaders
static const char* SPRITE_VERTEX_SHADER = R"(
#version 450 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec4 aColor;

out vec2 TexCoord;
out vec4 Color;

uniform mat4 uViewProjection;

void main() {
    gl_Position = uViewProjection * vec4(aPos, 0.0, 1.0);
    TexCoord = aTexCoord;
    Color = aColor;
}
)";

static const char* SPRITE_FRAGMENT_SHADER = R"(
#version 450 core
in vec2 TexCoord;
in vec4 Color;

out vec4 FragColor;

uniform sampler2D uTexture;

void main() {
    vec4 texColor = texture(uTexture, TexCoord);
    FragColor = texColor * Color;
}
)";

static const char* COLOR_VERTEX_SHADER = R"(
#version 450 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec4 aColor;

out vec4 Color;

uniform mat4 uViewProjection;

void main() {
    gl_Position = uViewProjection * vec4(aPos, 0.0, 1.0);
    Color = aColor;
}
)";

static const char* COLOR_FRAGMENT_SHADER = R"(
#version 450 core
in vec4 Color;

out vec4 FragColor;

void main() {
    FragColor = Color;
}
)";

SpriteRenderer::SpriteRenderer() = default;

SpriteRenderer::~SpriteRenderer() {
    if (m_vao != 0) glDeleteVertexArrays(1, &m_vao);
    if (m_vbo != 0) glDeleteBuffers(1, &m_vbo);
    if (m_ebo != 0) glDeleteBuffers(1, &m_ebo);
    if (m_whiteTexture != 0) glDeleteTextures(1, &m_whiteTexture);
}

bool SpriteRenderer::init() {
    // Compile shaders
    if (!m_spriteShader.loadFromSource(SPRITE_VERTEX_SHADER, SPRITE_FRAGMENT_SHADER)) {
        return false;
    }

    if (!m_colorShader.loadFromSource(COLOR_VERTEX_SHADER, COLOR_FRAGMENT_SHADER)) {
        return false;
    }

    // Create VAO
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    // Create VBO (dynamic, will be updated each frame)
    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, MAX_BATCH_SIZE * 4 * sizeof(SpriteVertex),
                 nullptr, GL_DYNAMIC_DRAW);

    // Create EBO (indices are predictable for quads)
    std::vector<u32> indices;
    indices.reserve(MAX_BATCH_SIZE * 6);
    for (u32 i = 0; i < MAX_BATCH_SIZE; ++i) {
        u32 offset = i * 4;
        indices.push_back(offset + 0);
        indices.push_back(offset + 1);
        indices.push_back(offset + 2);
        indices.push_back(offset + 2);
        indices.push_back(offset + 3);
        indices.push_back(offset + 0);
    }

    glGenBuffers(1, &m_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(u32),
                 indices.data(), GL_STATIC_DRAW);

    // Vertex attributes
    // Position
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex),
                          (void*)offsetof(SpriteVertex, position));
    glEnableVertexAttribArray(0);

    // TexCoord
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex),
                          (void*)offsetof(SpriteVertex, texCoord));
    glEnableVertexAttribArray(1);

    // Color
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex),
                          (void*)offsetof(SpriteVertex, color));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    // Create 1x1 white texture for colored quads
    glGenTextures(1, &m_whiteTexture);
    glBindTexture(GL_TEXTURE_2D, m_whiteTexture);
    u8 whitePixel[] = {255, 255, 255, 255};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);

    return true;
}

void SpriteRenderer::begin(const Camera& camera) {
    m_viewProjection = camera.getViewProjectionMatrix();
    m_drawCalls = 0;
    m_spriteCount = 0;

    // Clear batches
    m_batches.clear();
    m_colorBatch.vertices.clear();
    m_colorBatch.indices.clear();
    m_colorBatch.texture = nullptr;
}

void SpriteRenderer::end() {
    flush();
}

void SpriteRenderer::drawSprite(
    const Texture& texture,
    Vec2 position,
    Vec2 size,
    Vec4 uvRect,
    Vec4 color,
    f32 rotation,
    Vec2 origin,
    i32 layer
) {
    // Find or create batch for this texture and layer
    SpriteBatch* batch = nullptr;
    for (auto& b : m_batches) {
        if (b.texture == &texture && b.layer == layer) {
            batch = &b;
            break;
        }
    }

    if (!batch) {
        m_batches.push_back({});
        batch = &m_batches.back();
        batch->texture = &texture;
        batch->layer = layer;
    }

    // Calculate corners
    Vec2 originOffset = size * origin;

    Vec2 corners[4] = {
        {-originOffset.x, -originOffset.y},                    // Top-left
        {size.x - originOffset.x, -originOffset.y},            // Top-right
        {size.x - originOffset.x, size.y - originOffset.y},    // Bottom-right
        {-originOffset.x, size.y - originOffset.y}             // Bottom-left
    };

    // Apply rotation if needed
    if (rotation != 0.0f) {
        f32 c = std::cos(rotation);
        f32 s = std::sin(rotation);
        for (auto& corner : corners) {
            f32 x = corner.x * c - corner.y * s;
            f32 y = corner.x * s + corner.y * c;
            corner = Vec2(x, y);
        }
    }

    // Translate to final position
    for (auto& corner : corners) {
        corner += position;
    }

    // UV coordinates
    Vec2 uvMin = Vec2(uvRect.x, uvRect.y);
    Vec2 uvMax = Vec2(uvRect.x + uvRect.z, uvRect.y + uvRect.w);

    // Create vertices
    SpriteVertex vertices[4] = {
        {corners[0], {uvMin.x, uvMin.y}, color},
        {corners[1], {uvMax.x, uvMin.y}, color},
        {corners[2], {uvMax.x, uvMax.y}, color},
        {corners[3], {uvMin.x, uvMax.y}, color}
    };

    addQuadToBatch(*batch, vertices);
    m_spriteCount++;
}

void SpriteRenderer::drawQuad(
    Vec2 position,
    Vec2 size,
    Vec4 color,
    f32 rotation,
    Vec2 origin,
    i32 layer
) {
    (void)layer;  // TODO: layer sorting for color quads

    // Calculate corners
    Vec2 originOffset = size * origin;

    Vec2 corners[4] = {
        {-originOffset.x, -originOffset.y},
        {size.x - originOffset.x, -originOffset.y},
        {size.x - originOffset.x, size.y - originOffset.y},
        {-originOffset.x, size.y - originOffset.y}
    };

    // Apply rotation
    if (rotation != 0.0f) {
        f32 c = std::cos(rotation);
        f32 s = std::sin(rotation);
        for (auto& corner : corners) {
            f32 x = corner.x * c - corner.y * s;
            f32 y = corner.x * s + corner.y * c;
            corner = Vec2(x, y);
        }
    }

    // Translate
    for (auto& corner : corners) {
        corner += position;
    }

    SpriteVertex vertices[4] = {
        {corners[0], {0, 0}, color},
        {corners[1], {1, 0}, color},
        {corners[2], {1, 1}, color},
        {corners[3], {0, 1}, color}
    };

    addQuadToBatch(m_colorBatch, vertices);
    m_spriteCount++;
}

void SpriteRenderer::drawLine(Vec2 start, Vec2 end, Vec4 color, f32 thickness) {
    Vec2 dir = end - start;
    f32 length = glm::length(dir);
    if (length < 0.001f) return;

    dir /= length;
    Vec2 perp(-dir.y, dir.x);
    perp *= thickness * 0.5f;

    SpriteVertex vertices[4] = {
        {start - perp, {0, 0}, color},
        {start + perp, {1, 0}, color},
        {end + perp, {1, 1}, color},
        {end - perp, {0, 1}, color}
    };

    addQuadToBatch(m_colorBatch, vertices);
}

void SpriteRenderer::drawRectOutline(Vec2 position, Vec2 size, Vec4 color, f32 thickness) {
    Vec2 tl = position;
    Vec2 tr = position + Vec2(size.x, 0);
    Vec2 br = position + size;
    Vec2 bl = position + Vec2(0, size.y);

    drawLine(tl, tr, color, thickness);
    drawLine(tr, br, color, thickness);
    drawLine(br, bl, color, thickness);
    drawLine(bl, tl, color, thickness);
}

void SpriteRenderer::addQuadToBatch(SpriteBatch& batch, const SpriteVertex* vertices) {
    u32 baseIndex = static_cast<u32>(batch.vertices.size());

    batch.vertices.push_back(vertices[0]);
    batch.vertices.push_back(vertices[1]);
    batch.vertices.push_back(vertices[2]);
    batch.vertices.push_back(vertices[3]);

    batch.indices.push_back(baseIndex + 0);
    batch.indices.push_back(baseIndex + 1);
    batch.indices.push_back(baseIndex + 2);
    batch.indices.push_back(baseIndex + 2);
    batch.indices.push_back(baseIndex + 3);
    batch.indices.push_back(baseIndex + 0);
}

void SpriteRenderer::flush() {
    if (m_batches.empty() && m_colorBatch.vertices.empty()) return;

    glBindVertexArray(m_vao);

    // Sort batches by layer
    std::sort(m_batches.begin(), m_batches.end(),
              [](const SpriteBatch& a, const SpriteBatch& b) {
                  return a.layer < b.layer;
              });

    // Render textured batches
    m_spriteShader.bind();
    m_spriteShader.setMat4("uViewProjection", m_viewProjection);
    m_spriteShader.setInt("uTexture", 0);

    for (auto& batch : m_batches) {
        if (!batch.vertices.empty()) {
            flushBatch(batch);
        }
    }

    // Render color batch (non-textured)
    if (!m_colorBatch.vertices.empty()) {
        m_colorShader.bind();
        m_colorShader.setMat4("uViewProjection", m_viewProjection);
        flushBatch(m_colorBatch);
    }

    glBindVertexArray(0);
}

void SpriteRenderer::flushBatch(SpriteBatch& batch) {
    if (batch.vertices.empty()) return;

    // Bind texture
    if (batch.texture) {
        batch.texture->bind(0);
    } else {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, m_whiteTexture);
    }

    // Upload vertex data
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0,
                    batch.vertices.size() * sizeof(SpriteVertex),
                    batch.vertices.data());

    // Draw
    glDrawElements(GL_TRIANGLES,
                   static_cast<GLsizei>(batch.indices.size()),
                   GL_UNSIGNED_INT, nullptr);

    m_drawCalls++;
}

} // namespace saab
