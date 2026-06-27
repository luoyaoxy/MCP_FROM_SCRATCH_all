#include "logger/logger.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

int main() {
    std::ostringstream output;

    mcp::Logger logger(output);

    logger.set_level(mcp::LogLevel::Info);

    logger.debug("debug message");
    logger.info("info message");
    logger.error("error message");

    std::string text = output.str();

    assert(text.find("debug message") == std::string::npos);
    assert(text.find("[INFO] info message") != std::string::npos);
    assert(text.find("[ERROR] error message") != std::string::npos);

    output.str("");
    output.clear();

    logger.set_level("debug");
    logger.debug("debug visible");

    text = output.str();
    assert(text.find("[DEBUG] debug visible") != std::string::npos);

    output.str("");
    output.clear();

    logger.set_console_enabled(false);
    logger.error("hidden error");

    assert(output.str().empty());

    assert(mcp::log_level_from_string("trace") ==
           mcp::LogLevel::Trace);
    assert(mcp::log_level_from_string("DEBUG") ==
           mcp::LogLevel::Debug);
    assert(mcp::log_level_from_string("warning") ==
           mcp::LogLevel::Warn);
    assert(mcp::log_level_from_string("off") ==
           mcp::LogLevel::Off);

    bool invalid_level_error = false;

    try {
        mcp::log_level_from_string("bad-level");
    } catch (const std::invalid_argument&) {
        invalid_level_error = true;
    }

    assert(invalid_level_error);

    std::cout << "All logger tests passed.\n";
    return 0;
}