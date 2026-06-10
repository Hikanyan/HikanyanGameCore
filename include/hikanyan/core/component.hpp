#pragma once

#include <hikanyan/core/object.hpp>
#include <stdexcept>

namespace hikanyan {

class GameObject;

/// GameObject に追加される component の base class です。
/// lifecycle hook を override して、振る舞いを小さな部品として実装します。
class Component : public Object {
public:
    Component() = default;
    ~Component() override = default;

    /// update / fixed_update / draw の実行対象かを返します。
    [[nodiscard]] virtual bool is_enabled() const { return true; }

    /// component 生成直後の初期化 hook です。
    virtual void init() {}
    /// scene 開始前に依存関係を準備する hook です。
    virtual void awake() {}
    /// scene 開始時に一度だけ呼ぶ想定の hook です。
    virtual void start() {}
    /// frame ごとの game logic を処理します。
    virtual void update(float /*delta_time*/) {}
    /// fixed timestep の physics / simulation を処理します。
    virtual void fixed_update(float /*fixed_delta_time*/) {}
    /// rendering 側に処理を委譲したい場合の hook です。
    virtual void draw() {}
    /// enabled / active になった時の hook です。
    virtual void on_enable() {}
    /// disabled / inactive になった時の hook です。
    virtual void on_disable() {}

    /// 所有者 GameObject を設定します。通常は GameObject::add_component から呼ばれます。
    void set_owner(GameObject* owner) noexcept { owner_ = owner; }
    [[nodiscard]] GameObject* owner_ptr() noexcept { return owner_; }
    [[nodiscard]] const GameObject* owner_ptr() const noexcept { return owner_; }

    /// 所有者 GameObject を参照します。未設定の場合は logic error として扱います。
    [[nodiscard]] GameObject& owner() {
        if (owner_ == nullptr) {
            throw std::runtime_error("Component has no owner GameObject");
        }
        return *owner_;
    }

    /// const context 用の owner accessor です。
    [[nodiscard]] const GameObject& owner() const {
        if (owner_ == nullptr) {
            throw std::runtime_error("Component has no owner GameObject");
        }
        return *owner_;
    }

private:
    GameObject* owner_{nullptr};
};

} // namespace hikanyan
