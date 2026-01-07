#pragma once

#include "core/Types.hpp"
#include <string>

namespace saab {

class Texture {
public:
    Texture() = default;
    ~Texture();

    // Prevent copying
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // Move semantics
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    // Load from file
    bool loadFromFile(const std::string& path);

    // Create from raw data
    bool create(i32 width, i32 height, const u8* data, i32 channels = 4);

    // Bind to texture unit
    void bind(u32 unit = 0) const;
    void unbind() const;

    // Accessors
    u32 getId() const { return m_textureId; }
    i32 getWidth() const { return m_width; }
    i32 getHeight() const { return m_height; }
    Vec2i getSize() const { return Vec2i(m_width, m_height); }
    bool isValid() const { return m_textureId != 0; }

private:
    u32 m_textureId = 0;
    i32 m_width = 0;
    i32 m_height = 0;
};

} // namespace saab
