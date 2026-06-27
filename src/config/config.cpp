#include "config/config.h"

#include <fstream>
#include <stdexcept>

namespace mcp {

bool Config::load_from_file(const std::string& file_path) {
    last_error_.clear();

    try {
        std::ifstream input(file_path);

        if (!input.is_open()) {
            last_error_ = "Failed to open config file: " + file_path;
            return false;
        }

        Json config_json;
        input >> config_json;

        load_from_json(config_json);
        return true;

    } catch (const std::exception& error) {
        last_error_ = error.what();
        return false;
    }
}

void Config::load_from_json(const Json& config_json) {
    data_ = config_json;

    set_defaults();
    validate();
}

void Config::set_defaults() {
    if (!data_.contains("server") || !data_["server"].is_object()) {
        data_["server"] = Json::object();
    }

    Json& server = data_["server"];

    if (!server.contains("mode")) {
        server["mode"] = "stdio";
    }

    if (!server.contains("host")) {
        server["host"] = "127.0.0.1";
    }

    if (!server.contains("port")) {
        server["port"] = 8089;
    }

    if (!data_.contains("logging") || !data_["logging"].is_object()) {
        data_["logging"] = Json::object();
    }

    Json& logging = data_["logging"];

    if (!logging.contains("level")) {
        logging["level"] = "info";
    }

    if (!logging.contains("console")) {
        logging["console"] = true;
    }
}

void Config::validate() const {
    const Json& server = data_.at("server");

    if (!server.at("mode").is_string()) {
        throw std::invalid_argument("server.mode must be a string");
    }

    std::string mode = server.at("mode").get<std::string>();

    if (mode != "stdio" && mode != "http") {
        throw std::invalid_argument(
            "server.mode must be stdio or http"
        );
    }

    if (!server.at("host").is_string()) {
        throw std::invalid_argument("server.host must be a string");
    }

    if (server.at("host").get<std::string>().empty()) {
        throw std::invalid_argument("server.host cannot be empty");
    }

    if (!server.at("port").is_number_integer()) {
        throw std::invalid_argument("server.port must be an integer");
    }

    int port = server.at("port").get<int>();

    if (port < 1 || port > 65535) {
        throw std::invalid_argument(
            "server.port must be between 1 and 65535"
        );
    }

    const Json& logging = data_.at("logging");

    if (!logging.at("level").is_string()) {
        throw std::invalid_argument("logging.level must be a string");
    }

    std::string level = logging.at("level").get<std::string>();

    if (level != "trace" &&
        level != "debug" &&
        level != "info" &&
        level != "warn" &&
        level != "error" &&
        level != "critical") {
        throw std::invalid_argument("invalid logging.level");
    }

    if (!logging.at("console").is_boolean()) {
        throw std::invalid_argument(
            "logging.console must be a boolean"
        );
    }
}

std::string Config::server_mode() const {
    return data_.at("server").at("mode").get<std::string>();
}

std::string Config::server_host() const {
    return data_.at("server").at("host").get<std::string>();
}

int Config::server_port() const {
    return data_.at("server").at("port").get<int>();
}

std::string Config::log_level() const {
    return data_.at("logging").at("level").get<std::string>();
}

bool Config::log_console() const {
    return data_.at("logging").at("console").get<bool>();
}

std::string Config::last_error() const {
    return last_error_;
}

} // namespace mcp