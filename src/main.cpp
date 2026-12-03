#include "core/ProcessManager.hpp"
#include "ui/CommandParser.hpp"

#include <iostream>
#include <string>

int main() {
    cpusim::ProcessManager processManager;
    cpusim::CommandParser parser(processManager);

    std::cout << "==============================================\n";
    std::cout << "   Interactive CPU Scheduling Simulator (C++)\n";
    std::cout << "   Type 'help' for commands, 'exit' to quit.\n";
    std::cout << "==============================================\n";

    std::string line;
    while (true) {
        std::cout << "CPU-SIM> ";
        if (!std::getline(std::cin, line)) {
            break;
        }

        const cpusim::CommandResponse response = parser.execute(line);
        if (!response.output.empty()) {
            std::cout << response.output << "\n";
        }
        if (response.shouldExit) {
            break;
        }
    }

    return 0;
}
