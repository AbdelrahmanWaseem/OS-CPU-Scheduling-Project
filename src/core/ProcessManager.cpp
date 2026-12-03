#include "core/ProcessManager.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace cpusim {

std::string ProcessManager::normalizePid(const std::string& pid) {
    std::string normalized = pid;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    return normalized;
}

int ProcessManager::findIndexByPid(const std::string& pid) const {
    const std::string target = normalizePid(pid);
    for (std::size_t i = 0; i < processes_.size(); ++i) {
        if (processes_[i].pid == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

OperationResult ProcessManager::addProcess(int arrivalTime, int burstTime, int priority) {
    if (arrivalTime < 0) {
        return {false, "[ERROR] Arrival time cannot be negative."};
    }
    if (burstTime <= 0) {
        return {false, "[ERROR] Burst time must be greater than 0."};
    }
    if (priority < 0) {
        return {false, "[ERROR] Priority cannot be negative (use 0 or higher)."};
    }

    Process proc;
    proc.pid = "P" + std::to_string(nextId_++);
    proc.arrivalTime = arrivalTime;
    proc.burstTime = burstTime;
    proc.priority = priority;

    processes_.push_back(proc);

    std::ostringstream out;
    out << "[OK] Process " << proc.pid << " added (AT = " << proc.arrivalTime
        << ", BT = " << proc.burstTime << ", Priority = " << proc.priority << ")";
    return {true, out.str()};
}

OperationResult ProcessManager::deleteProcess(const std::string& pid) {
    const int idx = findIndexByPid(pid);
    if (idx < 0) {
        return {false, "[ERROR] Process '" + normalizePid(pid) + "' not found."};
    }

    const std::string removedPid = processes_[static_cast<std::size_t>(idx)].pid;
    processes_.erase(processes_.begin() + idx);
    return {true, "[OK] Process " + removedPid + " deleted."};
}

OperationResult ProcessManager::modifyProcess(const std::string& pid,
                                              int newArrivalTime,
                                              int newBurstTime) {
    const int idx = findIndexByPid(pid);
    if (idx < 0) {
        return {false, "[ERROR] Process '" + normalizePid(pid) + "' not found."};
    }
    if (newArrivalTime < 0) {
        return {false, "[ERROR] Arrival time cannot be negative."};
    }
    if (newBurstTime <= 0) {
        return {false, "[ERROR] Burst time must be greater than 0."};
    }

    Process& proc = processes_[static_cast<std::size_t>(idx)];
    proc.arrivalTime = newArrivalTime;
    proc.burstTime = newBurstTime;

    std::ostringstream out;
    out << "[OK] Process " << proc.pid << " updated (AT = " << proc.arrivalTime
        << ", BT = " << proc.burstTime << ", Priority = " << proc.priority << ")";
    return {true, out.str()};
}

OperationResult ProcessManager::setPriority(const std::string& pid, int newPriority) {
    const int idx = findIndexByPid(pid);
    if (idx < 0) {
        return {false, "[ERROR] Process '" + normalizePid(pid) + "' not found."};
    }
    if (newPriority < 0) {
        return {false, "[ERROR] Priority cannot be negative (use 0 or higher)."};
    }

    Process& proc = processes_[static_cast<std::size_t>(idx)];
    proc.priority = newPriority;

    std::ostringstream out;
    out << "[OK] Priority for " << proc.pid << " set to " << proc.priority << ".";
    return {true, out.str()};
}

std::string ProcessManager::formatProcessTable() const {
    if (processes_.empty()) {
        return "[INFO] No processes registered. Use 'add process <arrival_time> <burst_time> [priority]'.";
    }

    const std::string border = "+---------+--------------+------------+----------+";
    std::ostringstream out;
    out << border << "\n";
    out << "| Process | Arrival Time | Burst Time | Priority |\n";
    out << border << "\n";

    for (const auto& proc : processes_) {
        out << "| " << std::left << std::setw(7) << proc.pid
            << " | " << std::left << std::setw(12) << proc.arrivalTime
            << " | " << std::left << std::setw(10) << proc.burstTime
            << " | " << std::left << std::setw(8) << proc.priority << " |\n";
    }
    out << border;
    return out.str();
}

const std::vector<Process>& ProcessManager::getProcesses() const {
    return processes_;
}

bool ProcessManager::hasProcess(const std::string& pid) const {
    return findIndexByPid(pid) >= 0;
}

} // namespace cpusim
