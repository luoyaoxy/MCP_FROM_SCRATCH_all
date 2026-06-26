#pragma once

#include "json_rpc/request_processor.h"

#include <iosfwd>
#include <string>

namespace mcp {

class StdioTransport {
public:
    StdioTransport(
        RequestProcessor& processor,
        std::istream& input,
        std::ostream& output
    );

    bool run_once();

    void run();

private:
    bool read_message(std::string& body);

    void write_message(const Json& response);

    RequestProcessor& processor_;
    std::istream& input_;
    std::ostream& output_;
};

} // namespace mcp