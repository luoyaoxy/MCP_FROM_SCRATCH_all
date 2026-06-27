#include "config/config.h"

#include <cassert>
#include <fstream>
#include <iostream>

int main() {
    // 1. 测试完整配置
    mcp::Config config;

    config.load_from_json({
        {"server", {
            {"mode", "http"},
            {"host", "0.0.0.0"},
            {"port", 8089}
        }},
        {"logging", {
            {"level", "debug"},
            {"console", true}
        }}
    });

    assert(config.server_mode() == "http");
    assert(config.server_host() == "0.0.0.0");
    assert(config.server_port() == 8089);
    assert(config.log_level() == "debug");
    assert(config.log_console());

    // 2. 测试默认值
    mcp::Config default_config;
    default_config.load_from_json(mcp::Json::object());

    assert(default_config.server_mode() == "stdio");
    assert(default_config.server_host() == "127.0.0.1");
    assert(default_config.server_port() == 8089);
    assert(default_config.log_level() == "info");
    assert(default_config.log_console());

    // 3. 测试非法端口
    bool invalid_port_error = false;

    try {
        mcp::Config invalid_config;
        invalid_config.load_from_json({
            {"server", {
                {"port", 70000}
            }}
        });
    } catch (const std::invalid_argument&) {
        invalid_port_error = true;
    }

    assert(invalid_port_error);

    // 4. 测试非法模式
    bool invalid_mode_error = false;

    try {
        mcp::Config invalid_config;
        invalid_config.load_from_json({
            {"server", {
                {"mode", "tcp"}
            }}
        });
    } catch (const std::invalid_argument&) {
        invalid_mode_error = true;
    }

    assert(invalid_mode_error);

    // 5. 测试文件加载
    {
        std::ofstream output("test_server_config.json");
        output << R"({
            "server": {
                "mode": "http",
                "host": "127.0.0.1",
                "port": 9000
            },
            "logging": {
                "level": "warn",
                "console": false
            }
        })";
    }

    mcp::Config file_config;
    bool loaded = file_config.load_from_file("test_server_config.json");

    assert(loaded);
    assert(file_config.server_mode() == "http");
    assert(file_config.server_host() == "127.0.0.1");
    assert(file_config.server_port() == 9000);
    assert(file_config.log_level() == "warn");
    assert(!file_config.log_console());

    std::cout << "All config tests passed.\n";
    return 0;
}