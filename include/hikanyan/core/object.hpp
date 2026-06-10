#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>

namespace hikanyan {

/// すべての game object / component が共有する base object です。
/// 一意な id と表示用 name を持ち、copy は禁止して identity を保ちます。
class Object {
public:
    using Id = std::uint64_t;

    Object();
    explicit Object(std::string name);
    virtual ~Object() = default;

    Object(const Object&) = delete;
    Object& operator=(const Object&) = delete;
    Object(Object&&) noexcept = default;
    Object& operator=(Object&&) noexcept = default;

    /// 生成時に割り当てられた unique id を返します。
    [[nodiscard]] Id id() const noexcept { return id_; }

    /// Debug 表示や検索に使う object name を返します。
    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    void set_name(std::string name) { name_ = std::move(name); }

    /// Unity の Instantiate に近い helper です。所有権は shared_ptr で管理します。
    template <typename T, typename... Args>
    static std::shared_ptr<T> instantiate(Args&&... args) {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }

private:
    static Id next_id();

    Id id_;
    std::string name_{"DefaultName"};
};

} // namespace hikanyan
