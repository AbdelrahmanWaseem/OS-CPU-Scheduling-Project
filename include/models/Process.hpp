#pragma once

#include <string>

namespace cpusim {

/**
 * @brief Represents a single OS process and its scheduling attributes.
 *
 * Metrics (completionTime, waitingTime, turnaroundTime) are populated
 * when a scheduling algorithm runs (Milestone 2+).
 */
struct Process {
    std::string pid;          // Unique sequential ID, e.g. "P1", "P2"
    int arrivalTime = 0;      // >= 0
    int burstTime = 1;        // > 0
    int priority = 0;         // >= 0 (lower value = higher priority)

    // Scheduling result fields (used in later milestones)
    int completionTime = 0;
    int waitingTime = 0;
    int turnaroundTime = 0;
};

} // namespace cpusim
