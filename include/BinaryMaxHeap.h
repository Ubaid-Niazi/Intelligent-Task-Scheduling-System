#ifndef BINARY_MAX_HEAP_H
#define BINARY_MAX_HEAP_H
#include "Task.h"
#include <vector>
#include <stdexcept>
#include <utility>

class BinaryMaxHeap {
    std::vector<Task> heap;   // the array that hold the tree..
    void siftUp(std::size_t i) {
        while (i > 0) {
            std::size_t p = (i - 1) / 2;                      // parent
            if (!higherPriority(heap[i], heap[p])) break;
            std::swap(heap[i], heap[p]); 
            i = p;
        }
    }
    void siftDown(std::size_t i) {
        for (;;) {
            std::size_t l = 2*i + 1, r = 2*i + 2, best = i;   // children
            if (l < heap.size() && higherPriority(heap[l], heap[best])) 
            best = l;
            if (r < heap.size() && higherPriority(heap[r], heap[best])) 
            best = r;
            if (best == i) break;
            std::swap(heap[i], heap[best]); 
            i = best;
        }
    }
public:
    void push(const Task& t) { heap.push_back(t); siftUp(heap.size() - 1); } // O(log n)
    bool empty() const { return heap.empty(); }
    std::size_t size() const { return heap.size(); }
    const Task& peek() const {                                // O(1)
        if (empty()) throw std::runtime_error("No pending tasks.");
        return heap.front();
    }
    Task pop() {                                              // O(log n)
        if (empty()) throw std::runtime_error("No pending tasks.");
        Task result = heap.front();
        heap.front() = heap.back(); heap.pop_back();
        if (!heap.empty()) siftDown(0);
        return result;
    }
    std::size_t estimatedBytes() const { return heap.capacity() * sizeof(Task); }
};
#endif