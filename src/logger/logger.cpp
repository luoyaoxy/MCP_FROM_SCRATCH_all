#include "logger/logger.h"

#include <algorithm>
#include <cctype>
#include <ostream>
#include <stdexcept>

namespace mcp {

Logger::Logger(std::ostream& output)
    : output_(output) {}

void Logger::set_level(LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    level_ = level;
}

void Logger::set_level(const std::string& level) {
    set_level(log_level_from_string(level));
}

void Logger::set_console_enabled(bool enabled) {
    std::lock_guard<std::mutex> lock(mutex_);
    console_enabled_ = enabled;
}

LogLevel Logger::level() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return level_;
}

bool Logger::console_enabled() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return console_enabled_;
}

void Logger::trace(const std::string& message) {
    log(LogLevel::Trace, message);
}

void Logger::debug(const std::string& message) {
    log(LogLevel::Debug, message);
}

void Logger::info(const std::string& message) {
    log(LogLevel::Info, message);
}

void Logger::warn(const std::string& message) {
    log(LogLevel::Warn, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::Error, message);
}

void Logger::critical(const std::string& message) {
    log(LogLevel::Critical, message);
}

void Logger::log(
    LogLevel message_level,
    const std::string& message
) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (!console_enabled_) {
        return;
    }

    if (!should_log(message_level)) {
        return;
    }

    output_ << "[" << level_to_string(message_level) << "] "
            << message
            << '\n';

    output_.flush();
}

bool Logger::should_log(LogLevel message_level) const {
    return level_ != LogLevel::Off &&
           static_cast<int>(message_level) >=
           static_cast<int>(level_);
}

std::string Logger::level_to_string(LogLevel level) const {
    switch (level) {
        case LogLevel::Trace:
            return "TRACE";
        case LogLevel::Debug:
            return "DEBUG";
        case LogLevel::Info:
            return "INFO";
        case LogLevel::Warn:
            return "WARN";
        case LogLevel::Error:
            return "ERROR";
        case LogLevel::Critical:
            return "CRITICAL";
        case LogLevel::Off:
            return "OFF";
    }

    return "UNKNOWN";
}

LogLevel log_level_from_string(const std::string& level) {
    std::string normalized = level;

    std::transform(
        normalized.begin(),
        normalized.end(),
        normalized.begin(),
        [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        }
    );

    if (normalized == "trace") {
        return LogLevel::Trace;
    }

    if (normalized == "debug") {
        return LogLevel::Debug;
    }

    if (normalized == "info") {
        return LogLevel::Info;
    }

    if (normalized == "warn" ||
        normalized == "warning") {
        return LogLevel::Warn;
    }

    if (normalized == "error") {
        return LogLevel::Error;
    }

    if (normalized == "critical") {
        return LogLevel::Critical;
    }

    if (normalized == "off") {
        return LogLevel::Off;
    }

    throw std::invalid_argument(
        "Unknown log level: " + level
    );
}

} // namespace mcp