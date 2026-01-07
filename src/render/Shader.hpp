#pragma once

#include "core/Types.hpp"
#include <string>
#include <unordered_map>

namespace saab {

class Shader {
public:
    Shader() = default;
    ~Shader();

    // Prevent copying
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    // Move semantics
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    // Load and compile shader from source
    bool loadFromSource(const std::string& vertexSrc, const std::string& fragmentSrc);

    // Load from files
    bool loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);

    // Use this shader
    void bind() const;
    void unbind() const;

    // Uniform setters
    void setInt(const std::string& name, i32 value) const;
    void setFloat(const std::string& name, f32 value) const;
    void setVec2(const std::string& name, const Vec2& value) const;
    void setVec3(const std::string& name, const Vec3& value) const;
    void setVec4(const std::string& name, const Vec4& value) const;
    void setMat4(const std::string& name, const Mat4& value) const;

    // Accessors
    u32 getProgram() const { return m_program; }
    bool isValid() const { return m_program != 0; }

private:
    i32 getUniformLocation(const std::string& name) const;
    u32 compileShader(u32 type, const std::string& source);

private:
    u32 m_program = 0;
    mutable std::unordered_map<std::string, i32> m_uniformCache;
};

} // namespace saab
