#pragma once

#include <hikanyan/core/component.hpp>
#include <hikanyan/system/vector.hpp>

namespace hikanyan {

/// AABB 形式の 2D collision 判定 component です。
/// size と offset を使い、owner の Transform を中心として当たり判定します。
class BoxCollider2D : public Component {
public:
    [[nodiscard]] const Vector2& size() const noexcept { return size_; }
    [[nodiscard]] const Vector2& offset() const noexcept { return offset_; }

    void set_size(const Vector2& size) noexcept { size_ = size; }
    void set_offset(const Vector2& offset) noexcept { offset_ = offset; }

    /// owner の現在位置を使って、別 collider と交差しているか判定します。
    [[nodiscard]] bool intersects(const BoxCollider2D& other) const;
    /// 任意の position を指定して、移動予測などに使える交差判定を行います。
    [[nodiscard]] bool intersects_at(const Vector2& position, const BoxCollider2D& other, const Vector2& other_position) const;

    /// trigger 用 callback です。必要な component で override します。
    virtual void on_trigger_enter_2d(BoxCollider2D& /*other*/) {}
    /// collision 用 callback です。必要な component で override します。
    virtual void on_collision_enter_2d(BoxCollider2D& /*other*/) {}

private:
    Vector2 size_{1.0f, 1.0f};
    Vector2 offset_{0.0f, 0.0f};
};

} // namespace hikanyan
