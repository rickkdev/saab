#include "Texture.hpp"
#include <glad/gl.h>
#include <iostream>

// stb_image implementation (header-only)
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace saab {

Texture::~Texture() {
    if (m_textureId != 0) {
        glDeleteTextures(1, &m_textureId);
    }
}

Texture::Texture(Texture&& other) noexcept
    : m_textureId(other.m_textureId)
    , m_width(other.m_width)
    , m_height(other.m_height)
{
    other.m_textureId = 0;
    other.m_width = 0;
    other.m_height = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept {
    if (this != &other) {
        if (m_textureId != 0) {
            glDeleteTextures(1, &m_textureId);
        }
        m_textureId = other.m_textureId;
        m_width = other.m_width;
        m_height = other.m_height;
        other.m_textureId = 0;
        other.m_width = 0;
        other.m_height = 0;
    }
    return *this;
}

bool Texture::loadFromFile(const std::string& path) {
    // Flip image vertically for OpenGL (origin at bottom-left)
    stbi_set_flip_vertically_on_load(true);

    int width, height, channels;
    u8* data = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if (!data) {
        std::cerr << "Failed to load texture: " << path << "\n";
        std::cerr << "stbi error: " << stbi_failure_reason() << "\n";
        return false;
    }

    bool result = create(width, height, data, channels);

    stbi_image_free(data);

    if (result) {
        std::cout << "Loaded texture: " << path
                  << " (" << width << "x" << height << ", " << channels << " channels)\n";
    }

    return result;
}

bool Texture::create(i32 width, i32 height, const u8* data, i32 channels) {
    // Delete existing texture if any
    if (m_textureId != 0) {
        glDeleteTextures(1, &m_textureId);
    }

    m_width = width;
    m_height = height;

    // Determine format
    GLenum internalFormat, dataFormat;
    switch (channels) {
        case 1:
            internalFormat = GL_R8;
            dataFormat = GL_RED;
            break;
        case 3:
            internalFormat = GL_RGB8;
            dataFormat = GL_RGB;
            break;
        case 4:
        default:
            internalFormat = GL_RGBA8;
            dataFormat = GL_RGBA;
            break;
    }

    // Create texture
    glGenTextures(1, &m_textureId);
    glBindTexture(GL_TEXTURE_2D, m_textureId);

    // Set parameters (pixel art style - no filtering)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Upload data
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0,
                 dataFormat, GL_UNSIGNED_BYTE, data);

    glBindTexture(GL_TEXTURE_2D, 0);

    return true;
}

void Texture::bind(u32 unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, m_textureId);
}

void Texture::unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

} // namespace saab
