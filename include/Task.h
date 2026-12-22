#ifndef TASK_H
#define TASK_H
#include <string>
#include <cstddef>

struct Task {
    int id{};
    std::string name;
    int priority{};
    std::size_t arrivalOrder{};
};

// Counts comparisons. Only active when a file defines COUNT_OPS first.
inline unsigned long long g_cmp = 0;

// Higher priority wins; equal priority -> earlier arrival wins (FIFO).
inline bool higherPriority(const Task& a, const Task& b) {
#ifdef COUNT_OPS
    ++g_cmp;
#endif
    if (a.priority != b.priority) return a.priority > b.priority;
    return a.arrivalOrder < b.arrivalOrder;
}
#endif