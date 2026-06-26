#include "capabilities/capabilities.h" 

namespace mcp {
void register_prompts(McpServer& server) {
    Prompt code_review;

    code_review.name = "code_review";
    code_review.description = "Generate a code review prompt";

    PromptArgument code_argument;
    code_argument.name = "code";
    code_argument.description =  "Source code to review";
    code_argument.required = true;

    PromptArgument language_argument;
    language_argument.name = "language";
    language_argument.description = "Programming language";
    language_argument.required = true;

    code_review.arguments.push_back(code_argument);
    code_review.arguments.push_back(language_argument);

    server.register_prompt(
        code_review,
        [](const Json& arguments) -> std::vector<PromptMessage> {
            std::string code = arguments.at("code").get<std::string>();
            std::string language = arguments.at("language").get<std::string>();

            PromptMessage message;

            message.role = Role::User;

            message.content = {
                {"type", "text"},
                {
                    "text",
                    "Please review the following " + language + "code:\n\n" + code
                }
            };

            return {message};

        }
    );

}
}