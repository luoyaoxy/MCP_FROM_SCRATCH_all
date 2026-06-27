#include "capabilities/capabilities.h"
#include "config/config.h"
#include "json_rpc/dispatcher.h"
#include "json_rpc/request_processor.h"
#include "logger/logger.h"
#include "mcp/mcp_methods.h"
#include "mcp/mcp_server.h"
#include "transport/http_transport.h"
#include "transport/stdio_transport.h"

#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    std::string config_path = "config/server.json";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--config" && i + 1 < argc) {
            config_path = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            std::cout
                << "Usage: " << argv[0] << " [options]\n"
                << "Options:\n"
                << "  --config FILE       Config file path, default: config/server.json\n"
                << "  --mode stdio|http   Override run mode\n"
                << "  --host HOST         Override HTTP host\n"
                << "  --port PORT         Override HTTP port\n";
            return 0;
        }
    }

    mcp::Config config;

    if (!config.load_from_file(config_path)) {
        std::cerr << "Failed to load config: "
                  << config.last_error()
                  << std::endl;
        return 1;
    }

    mcp::Logger logger(std::cerr);
    logger.set_level(config.log_level());
    logger.set_console_enabled(config.log_console());

    std::string mode = config.server_mode();
    std::string host = config.server_host();
    int port = config.server_port();

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--mode" && i + 1 < argc) {
            mode = argv[++i];
        } else if (arg == "--host" && i + 1 < argc) {
            host = argv[++i];
        } else if (arg == "--port" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "--config" && i + 1 < argc) {
            ++i;
        }
    }

    try {
        logger.info("MCP Server starting");
        logger.info("Mode: " + mode);
        logger.info("Host: " + host);
        logger.info("Port: " + std::to_string(port));

        mcp::McpServer server;

        mcp::register_tools(server);
        mcp::register_resources(server);
        mcp::register_prompts(server);

        logger.info("Capabilities registered");

        mcp::JsonRpcDispatcher dispatcher;
        mcp::register_mcp_methods(dispatcher, server);

        logger.info("MCP methods registered");

        mcp::RequestProcessor processor(dispatcher);

        if (mode == "stdio") {
            logger.info("Starting stdio transport");

            mcp::StdioTransport transport(
                processor,
                std::cin,
                std::cout
            );

            transport.run();
        } else if (mode == "http") {
            logger.info(
                "HTTP server listening on " +
                host +
                ":" +
                std::to_string(port)
            );

            mcp::HttpTransport transport(
                processor,
                host,
                port
            );

            transport.run();
        } else {
            logger.error("Unknown mode: " + mode);
            return 1;
        }

        logger.info("Server shutdown complete");
        return 0;

    } catch (const std::exception& error) {
        logger.error(
            std::string("Fatal error: ") + error.what()
        );
        return 1;
    }
}