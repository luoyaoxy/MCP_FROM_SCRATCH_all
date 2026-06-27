#pragma once

#include <nlohmann/json.hpp>

#include <string>

namespace mcp {

using Json = nlohmann::json;

class Config {
public:
    bool load_from_file(const std::string& file_path);

    void load_from_json(const Json& config_json);

    std::string server_mode() const;
    std::string server_host() const;
    int server_port() const;

    std::string log_level() const;
    bool log_console() const;

    std::string last_error() const;

private:
    void set_defaults();
    void validate() const;

    Json data_;
    std::string last_error_;
};

} // namespace mcp