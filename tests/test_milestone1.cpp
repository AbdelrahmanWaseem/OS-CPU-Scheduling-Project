#include "core/ProcessManager.hpp"
#include "ui/CommandParser.hpp"

#include <cassert>
#include <iostream>
#include <string>

namespace {

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

void testSequentialIdsAndNoReuse() {
    cpusim::ProcessManager pm;
    cpusim::CommandParser parser(pm);

    auto r1 = parser.execute("add process 0 5");
    assert(contains(r1.output, "P1"));

    auto r2 = parser.execute("add process 2 3");
    assert(contains(r2.output, "P2"));

    auto r3 = parser.execute("add process 1 5 2");
    assert(contains(r3.output, "P3"));
    assert(contains(r3.output, "Priority = 2"));

    // Delete P2 and verify next added process is P4 (never P2).
    auto del = parser.execute("delete process P2");
    assert(contains(del.output, "[OK]"));
    assert(!pm.hasProcess("P2"));

    auto r4 = parser.execute("add process 4 6");
    assert(contains(r4.output, "P4"));
    assert(pm.getProcesses().size() == 3);
}

void testModifyAndSetPriority() {
    cpusim::ProcessManager pm;
    cpusim::CommandParser parser(pm);

    parser.execute("add process 0 5");

    // Case-insensitive PID lookup
    auto mod = parser.execute("modify process p1 3 9");
    assert(contains(mod.output, "[OK]"));
    assert(pm.getProcesses()[0].arrivalTime == 3);
    assert(pm.getProcesses()[0].burstTime == 9);

    auto prio = parser.execute("set priority p1 1");
    assert(contains(prio.output, "[OK]"));
    assert(pm.getProcesses()[0].priority == 1);
}

void testDisplayProcesses() {
    cpusim::ProcessManager pm;
    cpusim::CommandParser parser(pm);

    auto emptyDisp = parser.execute("display processes");
    assert(contains(emptyDisp.output, "[INFO]"));

    parser.execute("add process 0 5");
    parser.execute("add process 2 3 1");
    auto disp = parser.execute("display processes");
    assert(contains(disp.output, "| P1"));
    assert(contains(disp.output, "| P2"));
    assert(contains(disp.output, "Arrival Time"));
}

void testInputValidation() {
    cpusim::ProcessManager pm;
    cpusim::CommandParser parser(pm);

    // Negative arrival time
    assert(contains(parser.execute("add process -1 5").output, "[ERROR]"));
    // Zero and negative burst time
    assert(contains(parser.execute("add process 0 0").output, "[ERROR]"));
    assert(contains(parser.execute("add process 0 -3").output, "[ERROR]"));
    // Negative and non-numeric priority
    assert(contains(parser.execute("add process 0 5 -2").output, "[ERROR]"));
    assert(contains(parser.execute("add process 0 5 high").output, "[ERROR]"));
    // Partial numeric token (e.g. 5abc)
    assert(contains(parser.execute("add process 5abc 3").output, "[ERROR]"));
    // Missing / extra arguments
    assert(contains(parser.execute("add process 0").output, "[ERROR]"));
    assert(contains(parser.execute("add process 0 5 1 extra").output, "[ERROR]"));
    assert(contains(parser.execute("delete process").output, "[ERROR]"));
    assert(contains(parser.execute("modify process P1 1").output, "[ERROR]"));
    assert(contains(parser.execute("display").output, "[ERROR]"));
    // Unknown PID
    assert(contains(parser.execute("delete process P99").output, "[ERROR]"));
    assert(contains(parser.execute("modify process P99 1 2").output, "[ERROR]"));
    assert(contains(parser.execute("set priority P99 1").output, "[ERROR]"));
    // Unknown command
    assert(contains(parser.execute("foobar").output, "[ERROR]"));

    assert(pm.getProcesses().empty());
}

void testHelpAndExit() {
    cpusim::ProcessManager pm;
    cpusim::CommandParser parser(pm);

    auto helpRes = parser.execute("help");
    assert(!helpRes.shouldExit);
    assert(contains(helpRes.output, "add process"));

    auto badExit = parser.execute("exit now");
    assert(!badExit.shouldExit);
    assert(contains(badExit.output, "[ERROR]"));

    auto exitRes = parser.execute("exit");
    assert(exitRes.shouldExit);
}

} // namespace

int main() {
    testSequentialIdsAndNoReuse();
    testModifyAndSetPriority();
    testDisplayProcesses();
    testInputValidation();
    testHelpAndExit();

    std::cout << "All Milestone 1 tests passed!\n";
    return 0;
}
