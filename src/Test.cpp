#include <iostream>
#include "Task.h"
#include "UnsortedQueue.h"
#include "SortedLinkedList.h"
#include "BinaryMaxHeap.h"

template<class DS> void run(const char* label) {
    DS d;
    d.push({1, "A", 3, 0});
    d.push({2, "B", 9, 1});
    d.push({3, "C", 9, 2});
    d.push({4, "D", 5, 3});
    std::cout << label << ": ";
    while (!d.empty()) std::cout << d.pop().name << " ";
    std::cout << "\n";
}
int main() {
    run<UnsortedQueue>("Unsorted");
    run<SortedLinkedList>("SortedList");
    run<BinaryMaxHeap>("Heap");
}