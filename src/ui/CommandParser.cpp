#include "ui/CommandParser.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>

namespace cpusim {

CommandParser::CommandParser(ProcessManager& processManager)
    : processManager_(processManager) {}

std::vector<std::string> CommandParser::tokenize(const std::string& line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string CommandParser::toLower(const std::string& text) {
    std::string lower = text;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return lower;
}

bool CommandParser::tryParseInt(const std::string& token, int& outValue) {
    try {
        std::size_t pos = 0;
        const int value = std::stoi(token, &pos);
        if (pos != token.size()) {
            return false;
        }
        outValue = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

std::string CommandParser::formatHelp() {
    return
        "Available Commands:\n"
        "  add process <arrival_time> <burst_time> [priority]  Add a new process (default priority = 0)\n"
        "  delete process <process_id>                         Delete a process by ID (e.g., P1)\n"
        "  modify process <process_id> <new_at> <new_bt>       Modify arrival and burst times\n"
        "  set priority <process_id> <priority>                Update a process's priority (lower = higher)\n"
        "  display processes                                   Show all registered processes\n"
        "  help                                                Show this help message\n"
        "  exit                                                Quit the simulator";
}

CommandResponse CommandParser::execute(const std::string& inputLine) {
    const std::vector<std::string> tokens = tokenize(inputLine);
    if (tokens.empty()) {
        return {"", false};
    }

    const std::string cmd = toLower(tokens[0]);

    if (cmd == "help") {
        if (tokens.size() != 1) {
            return {"[ERROR] Usage: help", false};
        }
        return {formatHelp(), false};
    }

    if (cmd == "exit") {
        if (tokens.size() != 1) {
            return {"[ERROR] Usage: exit", false};
        }
        return {"Exiting CPU Scheduling Simulator. Goodbye!", true};
    }

    if (cmd == "add") {
        return handleAdd(tokens);
    }
    if (cmd == "delete") {
        return handleDelete(tokens);
    }
    if (cmd == "modify") {
        return handleModify(tokens);
    }
    if (cmd == "set") {
        return handleSet(tokens);
    }
    if (cmd == "display") {
        return handleDisplay(tokens);
    }

    return {"[ERROR] Unknown command '" + tokens[0] + "'. Type 'help' to see available commands.", false};
}

CommandResponse CommandParser::handleAdd(const std::vector<std::string>& tokens) {
    if (tokens.size() < 2 || toLower(tokens[1]) != "process") {
        return {"[ERROR] Usage: add process <arrival_time> <burst_time> [priority]", false};
    }
    if (tokens.size() != 4 && tokens.size() != 5) {
        return {"[ERROR] Usage: add process <arrival_time> <burst_time> [priority]", false};
    }

    int arrivalTime = 0;
    int burstTime = 0;
    int priority = 0;

    if (!tryParseInt(tokens[2], arrivalTime)) {
        return {"[ERROR] Invalid arrival time '" + tokens[2] + "'. Expected an integer.", false};
    }
    if (!tryParseInt(tokens[3], burstTime)) {
        return {"[ERROR] Invalid burst time '" + tokens[3] + "'. Expected an integer.", false};
    }
    if (tokens.size() == 5 && !tryParseInt(tokens[4], priority)) {
        return {"[ERROR] Invalid priority '" + tokens[4] + "'. Expected an integer.", false};
    }

    const OperationResult res = processManager_.addProcess(arrivalTime, burstTime, priority);
    return {res.message, false};
}

CommandResponse CommandParser::handleDelete(const std::vector<std::string>& tokens) {
    if (tokens.size() != 3 || toLower(tokens[1]) != "process") {
        return {"[ERROR] Usage: delete process <process_id>", false};
    }

    const OperationResult res = processManager_.deleteProcess(tokens[2]);
    return {res.message, false};
}

CommandResponse CommandParser::handleModify(const std::vector<std::string>& tokens) {
    if (tokens.size() != 5 || toLower(tokens[1]) != "process") {
        return {"[ERROR] Usage: modify process <process_id> <new_arrival> <new_burst>", false};
    }

    int newArrival = 0;
    int newBurst = 0;
    if (!tryParseInt(tokens[3], newArrival)) {
        return {"[ERROR] Invalid arrival time '" + tokens[3] + "'. Expected an integer.", false};
    }
    if (!tryParseInt(tokens[4], newBurst)) {
        return {"[ERROR] Invalid burst time '" + tokens[4] + "'. Expected an integer.", false};
    }

    const OperationResult res = processManager_.modifyProcess(tokens[2], newArrival, newBurst);
    return {res.message, false};
}

CommandResponse CommandParser::handleSet(const std::vector<std::string>& tokens) {
    if (tokens.size() != 4 || toLower(tokens[1]) != "priority") {
        return {"[ERROR] Usage: set priority <process_id> <priority>", false};
    }

    int priority = 0;
    if (!tryParseInt(tokens[3], priority)) {
        return {"[ERROR] Invalid priority '" + tokens[3] + "'. Expected an integer.", false};
    }

    const OperationResult res = processManager_.setPriority(tokens[2], priority);
    return {res.message, false};
}

CommandResponse CommandParser::handleDisplay(const std::vector<std::string>& tokens) const {
    if (tokens.size() != 2 || toLower(tokens[1]) != "processes") {
        return {"[ERROR] Usage: display processes", false};
    }

    return {processManager_.formatProcessTable(), false};
}

} // namespace cpusim
