#pragma once

#include <iosfwd>
#include <mutex>
#include <string>

namespace mcp {

enum class LogLevel {
    Trace = 0,
    Debug,
    Info,
    Warn,
    Error,
    Critical,
    Off
};

class Logger {
public:
    explicit Logger(std::ostream& output);

    void set_level(LogLevel level);
    void set_level(const std::string& level);

    void set_console_enabled(bool enabled);

    LogLevel level() const;

    bool console_enabled() const;

    void trace(const std::string& message);
    void debug(const std::string& message);
    void info(const std::string& message);
    void warn(const std::string& message);
    void error(const std::string& message);
    void critical(const std::string& message);

private:
    void log(LogLevel message_level, const std::string& message);

    bool should_log(LogLevel message_level) const;

    std::string level_to_string(LogLevel level) const;

    std::ostream& output_;
    LogLevel level_ = LogLevel::Info;
    bool console_enabled_ = true;
    mutable std::mutex mutex_;
};

LogLevel log_level_from_string(const std::string& level);

} // namespace mcp