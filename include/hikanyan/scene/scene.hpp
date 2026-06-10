#pragma once

#include <hikanyan/core/game_object.hpp>

#include <functional>
#include <list>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace hikanyan {

/// GameObject の collection と lifecycle を管理する scene です。
/// active な GameObject だけに update / draw 系処理を委譲します。
class Scene {
public:
    explicit Scene(std::string name = {});
    virtual ~Scene() = default;

    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    void set_name(std::string name) { name_ = std::move(name); }

    /// 名前付き GameObject を生成し、この scene に追加します。
    virtual std::shared_ptr<GameObject> create_game_object(const std::string& name);
    virtual void add_game_object(std::shared_ptr<GameObject> game_object);
    virtual void remove_game_object(const std::shared_ptr<GameObject>& game_object);
    virtual void clear();

    /// 最初に見つかった GameObject を name で検索します。
    [[nodiscard]] std::shared_ptr<GameObject> find_game_object_by_name(const std::string& name) const;
    /// 任意の predicate で GameObject を検索します。
    [[nodiscard]] std::vector<std::shared_ptr<GameObject>> find_game_objects_by_condition(
        const std::function<bool(const std::shared_ptr<GameObject>&)>& condition) const;

    virtual void init();
    virtual void awake();
    virtual void start();
    virtual void update(float delta_time);
    virtual void fixed_update(float fixed_delta_time);
    virtual void draw();
    virtual void on_enable();
    virtual void on_disable();

protected:
    /// active な GameObject だけに action を適用します。
    void for_each_active_game_object(const std::function<void(const std::shared_ptr<GameObject>&)>& action) const;

private:
    std::string name_;
    std::list<std::shared_ptr<GameObject>> game_objects_;
};

} // namespace hikanyan
