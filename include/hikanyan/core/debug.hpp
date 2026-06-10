#pragma once

#include <functional>
#include <iosfwd>
#include <mutex>
#include <string>

namespace hikanyan {

/// log の重要度を表す level です。
enum class LogLevel {
    Info,
    Warning,
    Error,
};

/// lightweight な logging facade です。
/// sink を差し替えることで、console / file / engine log へ出力先を変更できます。
class Debug {
public:
    using Sink = std::function<void(LogLevel, const std::string&)>;

    /// カスタム出力先を設定します。
    static void set_sink(Sink sink);
    /// 既定の出力先に戻します。
    static void reset_sink();

    static void log(const std::string& message);
    static void log_warning(const std::string& message);
    static void log_error(const std::string& message);

private:
    static void write(LogLevel level, const std::string& message);
    static Sink& sink();
    static std::mutex& mutex();
};

} // namespace hikanyan
