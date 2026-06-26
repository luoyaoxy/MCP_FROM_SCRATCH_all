#include "capabilities/capabilities.h"
#include "json_rpc/dispatcher.h"
#include "json_rpc/request_processor.h"
#include "mcp/mcp_methods.h"
#include "mcp/mcp_server.h"
#include "transport/http_transport.h"
#include "transport/stdio_transport.h"

#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    std::string mode = "stdio";
    std::string host = "127.0.0.1";
    int port = 8089;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--mode" && i + 1 < argc) {
            mode = argv[++i];
        } else if (arg == "--host" && i + 1 < argc) {
            host = argv[++i];
        } else if (arg == "--port" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "--help" || arg == "-h") {
            std::cout
                << "Usage: " << argv[0] << " [options]\n"
                << "Options:\n"
                << "  --mode stdio|http   Run mode, default: stdio\n"
                << "  --host HOST         HTTP host, default: 127.0.0.1\n"
                << "  --port PORT         HTTP port, default: 8089\n";
            return 0;
        }
    }

    try {
        mcp::McpServer server;

        mcp::register_tools(server);
        mcp::register_resources(server);
        mcp::register_prompts(server);

        mcp::JsonRpcDispatcher dispatcher;
        mcp::register_mcp_methods(dispatcher, server);

        mcp::RequestProcessor processor(dispatcher);

        if (mode == "stdio") {
            mcp::StdioTransport transport(
                processor,
                std::cin,
                std::cout
            );

            transport.run();
        } else if (mode == "http") {
            std::cout << "HTTP server listening on "
                      << host << ":" << port << std::endl;

            mcp::HttpTransport transport(
                processor,
                host,
                port
            );

            transport.run();
        } else {
            std::cerr << "Unknown mode: " << mode << std::endl;
            return 1;
        }

        return 0;

    } catch (const std::exception& error) {
        std::cerr << "Fatal error: "
                  << error.what()
                  << std::endl;
        return 1;
    }
}