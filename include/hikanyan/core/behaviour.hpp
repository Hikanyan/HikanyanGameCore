#pragma once

#include <hikanyan/core/component.hpp>

namespace hikanyan {

/// enabled state を持つ component です。
/// false の間は GameObject から update / draw 系 hook が呼ばれません。
class Behaviour : public Component {
public:
    ~Behaviour() override = default;

    [[nodiscard]] bool is_enabled() const override { return enabled_; }

    /// enabled の切り替え時だけ on_enable / on_disable を通知します。
    void set_enabled(bool enabled) {
        if (enabled_ == enabled) {
            return;
        }

        enabled_ = enabled;
        if (enabled_) {
            on_enable();
        } else {
            on_disable();
        }
    }

private:
    bool enabled_{true};
};

/// game logic を書くための marker class です。
/// ユーザー定義 component はこの class を継承すると意図が明確になります。
class MonoBehaviour : public Behaviour {
public:
    ~MonoBehaviour() override = default;
};

} // namespace hikanyan
