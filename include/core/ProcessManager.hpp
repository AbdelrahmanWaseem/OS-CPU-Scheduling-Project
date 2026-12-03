#pragma once

#include "models/Process.hpp"

#include <string>
#include <vector>

namespace cpusim {

/**
 * @brief Result returned by ProcessManager operations.
 */
struct OperationResult {
    bool success = false;
    std::string message;
};

/**
 * @brief Manages the active list of processes with unique sequential IDs.
 *
 * Deleted process IDs are never reused because nextId_ only increments.
 */
class ProcessManager {
public:
    /**
     * @brief Adds a new process with validated attributes and an auto-assigned PID.
     */
    OperationResult addProcess(int arrivalTime, int burstTime, int priority = 0);

    /**
     * @brief Deletes a process by its PID (case-insensitive, e.g., "P1" or "p1").
     */
    OperationResult deleteProcess(const std::string& pid);

    /**
     * @brief Modifies arrival time and burst time of an existing process.
     */
    OperationResult modifyProcess(const std::string& pid, int newArrivalTime, int newBurstTime);

    /**
     * @brief Updates the priority of an existing process.
     */
    OperationResult setPriority(const std::string& pid, int newPriority);

    /**
     * @brief Formats all registered processes as an ASCII table.
     */
    std::string formatProcessTable() const;

    /**
     * @brief Returns a read-only view of all processes.
     */
    const std::vector<Process>& getProcesses() const;

    /**
     * @brief Checks whether a process with the given PID exists.
     */
    bool hasProcess(const std::string& pid) const;

private:
    std::vector<Process> processes_;
    int nextId_ = 1;

    int findIndexByPid(const std::string& pid) const;
    static std::string normalizePid(const std::string& pid);
};

} // namespace cpusim
