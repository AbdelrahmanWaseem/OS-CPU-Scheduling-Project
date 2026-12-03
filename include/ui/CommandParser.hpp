#pragma once

#include "core/ProcessManager.hpp"

#include <string>
#include <vector>

namespace cpusim {

/**
 * @brief Output produced by executing a single terminal command.
 */
struct CommandResponse {
    std::string output;
    bool shouldExit = false;
};

/**
 * @brief Parses and validates user commands, delegating work to core modules.
 */
class CommandParser {
public:
    explicit CommandParser(ProcessManager& processManager);

    /**
     * @brief Executes one line of user input and returns the formatted response.
     */
    CommandResponse execute(const std::string& inputLine);

    /**
     * @brief Returns the formatted help text listing all supported commands.
     */
    static std::string formatHelp();

private:
    ProcessManager& processManager_;

    static std::vector<std::string> tokenize(const std::string& line);
    static std::string toLower(const std::string& text);
    static bool tryParseInt(const std::string& token, int& outValue);

    CommandResponse handleAdd(const std::vector<std::string>& tokens);
    CommandResponse handleDelete(const std::vector<std::string>& tokens);
    CommandResponse handleModify(const std::vector<std::string>& tokens);
    CommandResponse handleSet(const std::vector<std::string>& tokens);
    CommandResponse handleDisplay(const std::vector<std::string>& tokens) const;
};

} // namespace cpusim
