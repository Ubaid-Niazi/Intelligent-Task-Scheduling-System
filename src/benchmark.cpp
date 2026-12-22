#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include "Task.h"
#include "UnsortedQueue.h"
#include "SortedLinkedList.h"
#include "BinaryMaxHeap.h"

using Clock = std::chrono::steady_clock;

static std::vector<Task> makeTasks(int n, const std::string& pattern, unsigned seed) {
    std::vector<Task> v; v.reserve(n);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(1, 10);
    for (int i = 0; i < n; ++i) {
        int p = dist(rng);
        if (pattern == "Sorted") p = 1 + (i % 10);
        else if (pattern == "Reverse") p = 10 - (i % 10);
        else if (pattern == "Repeated") p = 5;
        v.push_back(Task{i + 1, "Task_" + std::to_string(i + 1), p, static_cast<std::size_t>(i)});
    }
    return v;
}

template<class DS>
static long long measure(const std::vector<Task>& in, std::size_t& mem) {
    DS ds;
    auto s = Clock::now();
    for (const auto& t : in) ds.push(t);
    mem = ds.estimatedBytes();          // measure memory while full
    while (!ds.empty()) ds.pop();
    auto e = Clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(e - s).count();
}

static double median(std::vector<long long> x) {
    std::sort(x.begin(), x.end());
    if (x.size() % 2) return (double)x[x.size() / 2];
    return (x[x.size() / 2 - 1] + x[x.size() / 2]) / 2.0;
}

int main(int argc, char** argv) {
    std::string out = (argc > 1 ? argv[1] : "benchmark_results.csv");
    std::ofstream f(out);
    if (!f) { std::cerr << "Cannot create " << out << "\n"; return 1; }
    f << "approach,workload,n,trials,median_time_us,mean_time_us,estimated_memory_bytes,status\n";

    const int sizes[] = {100, 1000, 10000, 100000};
    const std::string patterns[] = {"Random", "Sorted", "Reverse", "Repeated"};

    for (int n : sizes) for (const auto& pat : patterns) {
        for (int a = 0; a < 3; ++a) {
            std::string name = a == 0 ? "UnsortedQueueScan"
                             : (a == 1 ? "SortedLinkedList" : "BinaryMaxHeap");
            if (n == 100000 && a < 2) {
                f << name << "," << pat << "," << n << ",0,0,0,0,SKIPPED_O_N2_NOT_FEASIBLE\n";
                continue;
            }
            std::vector<long long> times;
            std::size_t mem = 0;
            for (int t = 0; t < 5; ++t) {
                auto in = makeTasks(n, pat, 2026 + t);
                std::size_t m = 0; long long us;
                if (a == 0) us = measure<UnsortedQueue>(in, m);
                else if (a == 1) us = measure<SortedLinkedList>(in, m);
                else us = measure<BinaryMaxHeap>(in, m);
                times.push_back(us);
                mem = std::max(mem, m);
            }
            double mean = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
            f << name << "," << pat << "," << n << ",5," << median(times) << ","
              << std::fixed << std::setprecision(2) << mean << "," << mem << ",COMPLETED\n";
            std::cout << name << " | " << pat << " | n=" << n
                      << " | median " << median(times) << " us\n";
        }
    }
    std::cout << "Done. Saved to " << out << "\n";
}