#pragma once

#include <hikanyan/scene/scene.hpp>

#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>

namespace hikanyan {

/// 複数の Scene を登録し、現在の active scene を操作する manager です。
/// scene 切り替えと lifecycle forwarding を一か所にまとめます。
class SceneManager {
public:
    /// name を key にして scene を登録します。
    void add_scene(const std::string& name, std::shared_ptr<Scene> scene);
    /// 登録済み scene を active scene にします。見つからない場合は false を返します。
    [[nodiscard]] bool set_active_scene(const std::string& name);
    /// 登録とは別に、直接 active scene を設定します。
    void set_current_scene(std::shared_ptr<Scene> scene);
    [[nodiscard]] std::shared_ptr<Scene> current_scene() const;
    [[nodiscard]] std::size_t scene_count() const;

    /// scene を読み込み、active scene として開始対象にします。
    void load_scene(const std::string& name);
    void unload_scene(const std::string& name);
    void clear_current_scene();

    void start();
    void update(float delta_time);
    void fixed_update(float fixed_delta_time);
    void draw();

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::shared_ptr<Scene>> scenes_;
    std::shared_ptr<Scene> active_scene_;
};

} // namespace hikanyan
