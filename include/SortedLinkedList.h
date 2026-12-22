#ifndef SORTED_LINKED_LIST_H
#define SORTED_LINKED_LIST_H
#include "Task.h"
#include <list>
#include <stdexcept>

class SortedLinkedList {
    std::list<Task> tasks;   // list show here doubly link list..
public:
    void push(const Task& t) {                                // O(n)
        auto it = tasks.begin();    // it = iterator (position-marker)..
        while (it != tasks.end() && !higherPriority(t, *it))  // "keep going while t is not better than it"
        ++it;
        tasks.insert(it, t);   // place the new task just before the marker..
    }
    bool empty() const { return tasks.empty(); }
    std::size_t size() const { return tasks.size(); }
    const Task& peek() const {                                // O(1)
        if (empty()) throw std::runtime_error("No pending tasks.");
        return tasks.front();
    }
    Task pop() {                                              // O(1)
        if (empty()) throw std::runtime_error("No pending tasks.");
        Task r = tasks.front(); 
        tasks.pop_front();   // pop the front while return it in next step..
        return r;
    }
    std::size_t estimatedBytes() const {
        return tasks.size() * (sizeof(Task) + 2 * sizeof(void*));  // void point to any pointer,  
        //use the same memory of each pointer at the time
    }
    // linked list use more memory because of extra pointers, next and prev..
};
#endif