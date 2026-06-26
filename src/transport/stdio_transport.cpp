#include "transport/stdio_transport.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace mcp {

StdioTransport::StdioTransport(
    RequestProcessor& processor,
    std::istream& input,
    std::ostream& output
)
    : processor_(processor),
      input_(input),
      output_(output) {}

bool StdioTransport::run_once() {
    std::string body;

    if (!read_message(body)) {
        return false;
    }

    std::optional<Json> response =
        processor_.process_string(body);

    if (response.has_value()) {
        write_message(response.value());
    }

    return true;
}

void StdioTransport::run() {
    while (run_once()) {
    }
}

bool StdioTransport::read_message(std::string& body) {
    body.clear();

    std::string line;
    bool has_content_length = false;
    std::size_t content_length = 0;

    while (std::getline(input_, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.empty()) {
            break;
        }

        auto colon_pos = line.find(':');
        if (colon_pos == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, colon_pos);
        std::string value = line.substr(colon_pos + 1);

        std::transform(
            key.begin(),
            key.end(),
            key.begin(),
            [](unsigned char ch) {
                return static_cast<char>(std::tolower(ch));
            }
        );

        std::size_t value_start =
            value.find_first_not_of(" \t");

        if (value_start != std::string::npos) {
            value = value.substr(value_start);
        }

        if (key == "content-length") {
            content_length =
                static_cast<std::size_t>(std::stoul(value));
            has_content_length = true;
        }
    }

    if (!has_content_length) {
        return false;
    }

    body.resize(content_length);

    if (content_length == 0) {
        return true;
    }

    input_.read(&body[0], static_cast<std::streamsize>(content_length));

    return static_cast<std::size_t>(input_.gcount()) == content_length;
}

void StdioTransport::write_message(const Json& response) {
    std::string body = response.dump();

    output_ << "Content-Length: "
            << body.size()
            << "\r\n\r\n"
            << body;

    output_.flush();
}

} // namespace mcp