#pragma once

#include <hikanyan/components/box_collider2d.hpp>
#include <hikanyan/components/transform.hpp>
#include <hikanyan/core/behaviour.hpp>
#include <hikanyan/core/object.hpp>

#include <memory>
#include <ranges>
#include <stdexcept>
#include <typeindex>
#include <typeinfo>
#include <type_traits>
#include <unordered_map>
#include <utility>

namespace hikanyan {

/// component を所有し、lifecycle をまとめて実行する entity です。
/// 生成時に Transform を自動追加し、同じ型の component は 1 つだけ保持します。
class GameObject : public Object {
public:
    GameObject();
    explicit GameObject(std::string name);
    ~GameObject() override = default;

    /// scene update の対象かを返します。
    [[nodiscard]] bool active() const noexcept { return active_; }
    void set_active(bool active) noexcept { active_ = active; }

    /// gameplay 側で分類に使う任意の tag です。
    [[nodiscard]] const std::string& tag() const noexcept { return tag_; }
    void set_tag(std::string tag) { tag_ = std::move(tag); }

    /// 指定した型の component を取得します。存在しない場合は nullptr を返します。
    template <typename T>
    [[nodiscard]] T* get_component() const {
        const auto it = components_.find(std::type_index(typeid(T)));
        if (it == components_.end()) {
            return nullptr;
        }
        return dynamic_cast<T*>(it->second.get());
    }

    /// component を追加し、owner をこの GameObject に設定します。
    template <typename T, typename... Args>
    T& add_component(Args&&... args) {
        static_assert(std::is_base_of_v<Component, T>, "T must derive from Component");

        const auto type = std::type_index(typeid(T));
        if (components_.contains(type)) {
            throw std::logic_error("Component already exists on this GameObject");
        }

        auto component = std::make_shared<T>(std::forward<Args>(args)...);
        auto& reference = *component;
        component->set_owner(this);
        components_.emplace(type, std::move(component));
        return reference;
    }

    /// 指定した型の component を削除します。存在しない場合は何もしません。
    template <typename T>
    void remove_component() {
        components_.erase(std::type_index(typeid(T)));
    }

    /// 必須 component として Transform を取得します。
    [[nodiscard]] Transform& transform();
    [[nodiscard]] const Transform& transform() const;
    /// 必須 component として BoxCollider2D を取得します。
    [[nodiscard]] BoxCollider2D& collider();
    [[nodiscard]] const BoxCollider2D& collider() const;

    void init();
    void awake();
    void start();
    void update(float delta_time);
    void fixed_update(float fixed_delta_time);
    void draw();
    void on_enable();
    void on_disable();

private:
    template <typename T>
    [[nodiscard]] T& require_component(const char* message) const {
        auto* component = get_component<T>();
        if (component == nullptr) {
            throw std::runtime_error(message);
        }
        return *component;
    }

    std::unordered_map<std::type_index, std::shared_ptr<Component>> components_;
    std::string tag_;
    bool active_{true};
};

} // namespace hikanyan
