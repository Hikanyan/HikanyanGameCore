#pragma once

#include <cmath>

namespace hikanyan {

/// 2D 座標や速度を扱う small vector です。
/// engine 依存の math type を避けるため、必要最小限の演算だけを持ちます。
struct Vector2 {
    float x{0.0f};
    float y{0.0f};

    constexpr Vector2() = default;
    constexpr Vector2(float x_value, float y_value) : x(x_value), y(y_value) {}

    [[nodiscard]] constexpr Vector2 operator+(const Vector2& other) const { return {x + other.x, y + other.y}; }
    [[nodiscard]] constexpr Vector2 operator-(const Vector2& other) const { return {x - other.x, y - other.y}; }
    [[nodiscard]] constexpr Vector2 operator*(float scalar) const { return {x * scalar, y * scalar}; }
    [[nodiscard]] constexpr Vector2 operator/(float scalar) const { return {x / scalar, y / scalar}; }

    constexpr Vector2& operator+=(const Vector2& other) { x += other.x; y += other.y; return *this; }
    constexpr Vector2& operator-=(const Vector2& other) { x -= other.x; y -= other.y; return *this; }
    constexpr Vector2& operator*=(float scalar) { x *= scalar; y *= scalar; return *this; }
    constexpr Vector2& operator/=(float scalar) { x /= scalar; y /= scalar; return *this; }

    /// vector の長さを返します。
    [[nodiscard]] float magnitude() const { return std::sqrt(x * x + y * y); }
};

/// 3D 座標や Transform の値を扱う small vector です。
struct Vector3 {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};

    constexpr Vector3() = default;
    constexpr Vector3(float x_value, float y_value, float z_value) : x(x_value), y(y_value), z(z_value) {}

    [[nodiscard]] constexpr Vector3 operator+(const Vector3& other) const { return {x + other.x, y + other.y, z + other.z}; }
    [[nodiscard]] constexpr Vector3 operator-(const Vector3& other) const { return {x - other.x, y - other.y, z - other.z}; }
    [[nodiscard]] constexpr Vector3 operator*(float scalar) const { return {x * scalar, y * scalar, z * scalar}; }
    [[nodiscard]] constexpr Vector3 operator/(float scalar) const { return {x / scalar, y / scalar, z / scalar}; }

    constexpr Vector3& operator+=(const Vector3& other) { x += other.x; y += other.y; z += other.z; return *this; }
    constexpr Vector3& operator-=(const Vector3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
    constexpr Vector3& operator*=(float scalar) { x *= scalar; y *= scalar; z *= scalar; return *this; }
    constexpr Vector3& operator/=(float scalar) { x /= scalar; y /= scalar; z /= scalar; return *this; }

    /// vector の長さを返します。
    [[nodiscard]] float magnitude() const { return std::sqrt(x * x + y * y + z * z); }
};

} // namespace hikanyan
