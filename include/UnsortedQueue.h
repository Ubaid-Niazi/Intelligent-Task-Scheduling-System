#ifndef UNSORTED_QUEUE_H
#define UNSORTED_QUEUE_H
#include "Task.h"
#include <vector>
#include <stdexcept>  // use for runtime_error..

class UnsortedQueue {
    std::vector<Task> tasks;
    std::size_t bestIndex() const {  // size_t is unsigned integers..
        std::size_t best = 0;
        for (std::size_t i = 1; i < tasks.size(); ++i)
            if (higherPriority(tasks[i], tasks[best])) 
            best = i;
        return best;
    }
public:
    void push(const Task& t) { tasks.push_back(t); }          // O(1)
    bool empty() const { return tasks.empty(); }
    std::size_t size() const { return tasks.size(); }      // how many tasks are performed..

    const Task& peek() const {                                // O(n)
        if (empty()) throw std::runtime_error("No pending tasks.");
        return tasks[bestIndex()];
    }
    Task pop() {                                              // O(n)
        if (empty()) throw std::runtime_error("No pending tasks.");
        std::size_t b = bestIndex();
        Task result = tasks[b];
        tasks.erase(tasks.begin() + static_cast<std::ptrdiff_t>(b));
        return result;  // returning the poped value..
    }
    std::size_t estimatedBytes() const { 
        return tasks.capacity() * sizeof(Task); }
        // this function tell the approximate memory usage in bytes..
};
#endif