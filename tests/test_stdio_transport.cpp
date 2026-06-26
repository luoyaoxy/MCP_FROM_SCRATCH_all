#include "json_rpc/dispatcher.h"
#include "json_rpc/request_processor.h"
#include "transport/stdio_transport.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

std::string make_frame(const mcp::Json& request) {
    std::string body = request.dump();

    std::ostringstream output;
    output << "Content-Length: "
           << body.size()
           << "\r\n\r\n"
           << body;

    return output.str();
}

mcp::Json parse_frame(const std::string& frame) {
    std::string header = "Content-Length:";
    std::size_t header_pos = frame.find(header);
    assert(header_pos != std::string::npos);

    std::size_t line_end = frame.find("\r\n", header_pos);
    assert(line_end != std::string::npos);

    std::size_t body_pos = frame.find("\r\n\r\n", line_end);
    assert(body_pos != std::string::npos);

    std::string length_text =
        frame.substr(
            header_pos + header.size(),
            line_end - (header_pos + header.size())
        );

    std::size_t value_start =
        length_text.find_first_not_of(" \t");

    if (value_start != std::string::npos) {
        length_text = length_text.substr(value_start);
    }

    std::size_t content_length =
        static_cast<std::size_t>(std::stoul(length_text));

    std::string body =
        frame.substr(body_pos + 4, content_length);

    return mcp::Json::parse(body);
}

int main() {
    mcp::JsonRpcDispatcher dispatcher;

    dispatcher.registerHandler(
        "add",
        [](const mcp::Json& params) -> mcp::Json {
            int a = params.at("a").get<int>();
            int b = params.at("b").get<int>();

            return {
                {"result", a + b}
            };
        }
    );

    dispatcher.registerHandler(
        "echo",
        [](const mcp::Json& params) -> mcp::Json {
            return {
                {"message", params.at("message")}
            };
        }
    );

    mcp::RequestProcessor processor(dispatcher);

    std::stringstream input;
    std::stringstream output;

    input << make_frame({
        {"jsonrpc", "2.0"},
        {"id", 1},
        {"method", "add"},
        {"params", {
            {"a", 10},
            {"b", 20}
        }}
    });

    mcp::StdioTransport transport(
        processor,
        input,
        output
    );

    bool handled = transport.run_once();
    assert(handled);

    mcp::Json response =
        parse_frame(output.str());

    assert(response["jsonrpc"] == "2.0");
    assert(response["id"] == 1);
    assert(response["result"]["result"] == 30);

    std::stringstream notification_input;
    std::stringstream notification_output;

    notification_input << make_frame({
        {"jsonrpc", "2.0"},
        {"method", "echo"},
        {"params", {
            {"message", "hello"}
        }}
    });

    mcp::StdioTransport notification_transport(
        processor,
        notification_input,
        notification_output
    );

    bool notification_handled =
        notification_transport.run_once();

    assert(notification_handled);
    assert(notification_output.str().empty());

    std::cout << "All stdio transport tests passed.\n";
    return 0;
}