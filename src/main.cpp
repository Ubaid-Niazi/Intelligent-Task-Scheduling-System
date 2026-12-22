#define COUNT_OPS            // tells Task.h to count comparisons
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include "Task.h"
#include "UnsortedQueue.h"
#include "SortedLinkedList.h"
#include "BinaryMaxHeap.h"
using namespace std;

// ============ DATA (shared by all functions) ============
UnsortedQueue    unsortedQ;      // approach A
SortedLinkedList sortedL;        // approach B
BinaryMaxHeap    maxHeap;        // approach C

vector<Task>   pending;          // waiting tasks, kept in ARRIVAL order
vector<string> history;          // names of tasks already executed
int nextId = 1;
int nextArrival = 0;

// comparisons each approach has made so far (for the scoreboard)
unsigned long long cmpA = 0, cmpB = 0, cmpC = 0;

// ============ SMALL HELPERS ============

// Ask for a number between low and high. Repeats until the input is valid.
int readInt(string prompt, int low, int high) {
    int v;
    while (true) {
        cout << prompt;
        cin >> v;
        if (cin.fail()) {                 // the user typed letters
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please type a number.\n";
            continue;
        }
        cin.ignore(1000, '\n');           // throw away the Enter key
        if (v >= low && v <= high) return v;
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}

// Draw a bar of '#' characters. The biggest value gets 30 characters.
void printBar(double value, double biggest) {
    int length = (int)(value / biggest * 30);
    if (length < 1) length = 1;
    for (int i = 0; i < length; i++) cout << "#";
}

// ============ 1. ADD A TASK ============
void addTask(string name, int priority) {
    Task t;
    t.id = nextId;
    t.name = name;
    t.priority = priority;
    t.arrivalOrder = nextArrival;
    nextId++;
    nextArrival++;

    // Put the SAME task into all three structures.
    // g_cmp counts comparisons, so reset it, push, then read it.
    g_cmp = 0;  unsortedQ.push(t);  cmpA += g_cmp;
    g_cmp = 0;  sortedL.push(t);    cmpB += g_cmp;
    g_cmp = 0;  maxHeap.push(t);    cmpC += g_cmp;

    pending.push_back(t);
    cout << "Added as Arrival #" << nextArrival << ".\n";
}

// ============ 2. SHOW TASKS (arrival order vs run order) ============
void showTasks() {
    if (pending.empty()) {
        cout << "No pending tasks.\n";
        return;
    }

    // To learn the run order, copy the heap and pop the COPY until empty.
    // The first task popped runs 1st, the next runs 2nd, and so on.
    BinaryMaxHeap copy = maxHeap;
    vector<int> runOrder(nextId + 1, 0);   // runOrder[id] = position
    int place = 1;
    while (!copy.empty()) {
        Task t = copy.pop();
        runOrder[t.id] = place;
        place++;
    }

    cout << "\n" << left << setw(10) << "Arrival" << setw(6) << "ID"
         << setw(22) << "Task" << setw(14) << "Priority" << "Run order\n";
    cout << "--------------------------------------------------------\n";
    for (Task t : pending) {
        cout << left << setw(10) << ("#" + to_string(t.arrivalOrder + 1))
             << setw(6) << t.id << setw(22) << t.name
             << setw(14) << t.priority;
        if (runOrder[t.id] == 1) cout << "NEXT";
        else cout << "#" << runOrder[t.id];
        cout << "\n";
    }
    cout << "--------------------------------------------------------\n";
    cout << "Same priority? The smaller Arrival # runs first (FIFO).\n";
}

// ============ 3. EXECUTE THE NEXT TASK ============
void executeNext() {
    if (pending.empty()) {
        cout << "No pending tasks.\n";
        return;
    }

    // Each structure removes its own best task.
    g_cmp = 0;  Task a = unsortedQ.pop();  cmpA += g_cmp;
    g_cmp = 0;  Task b = sortedL.pop();    cmpB += g_cmp;
    g_cmp = 0;  Task c = maxHeap.pop();    cmpC += g_cmp;

    // Remove that task from the pending list too.
    for (int i = 0; i < (int)pending.size(); i++) {
        if (pending[i].id == c.id) {
            pending.erase(pending.begin() + i);
            break;
        }
    }
    history.push_back(c.name);

    cout << "EXECUTED: " << c.name << "  (Priority " << c.priority
         << ", Arrival #" << c.arrivalOrder + 1 << ")";
    // All three must pick the same task. If not, something is wrong.
    if (a.id == b.id && b.id == c.id) cout << "  [PASS: all 3 agree]\n";
    else cout << "  [FAIL]\n";
}

void showHistory() {
    cout << "Order so far: ";
    for (int i = 0; i < (int)history.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << history[i];
    }
    cout << "\n";
}

// ============ 4. SCOREBOARD ============
void scoreboard() {
    double biggest = cmpA;
    if (cmpB > biggest) biggest = cmpB;
    if (cmpC > biggest) biggest = cmpC;
    if (biggest == 0) biggest = 1;           // nothing has happened yet

    cout << "\nSCOREBOARD: comparisons made so far (fewer = better)\n";
    cout << "--------------------------------------------------------\n";
    cout << left << setw(15) << "Unsorted scan";
    printBar(cmpA, biggest);
    cout << " " << cmpA << "\n";
    cout << left << setw(15) << "Sorted list";
    printBar(cmpB, biggest);
    cout << " " << cmpB << "\n";
    cout << left << setw(15) << "Max heap";
    printBar(cmpC, biggest);
    cout << " " << cmpC << "\n";
    cout << "--------------------------------------------------------\n";

    string best = "Unsorted scan";
    double least = cmpA;
    if (cmpB < least) { least = cmpB; best = "Sorted list"; }
    if (cmpC < least) { least = cmpC; best = "Max heap"; }
    cout << "Fewest comparisons: " << best << "\n";
    cout << "(With few tasks the gap is small. Use the Speed Race for big inputs.)\n";
}

// ============ 5. SPEED RACE ============
struct Result {
    double ms;                    // time taken in milliseconds
    unsigned long long cmps;      // comparisons made
    unsigned long long check;     // fingerprint of the execution order
};

// The three functions are almost identical: insert all, then execute all.
Result raceUnsorted(vector<Task>& tasks) {
    UnsortedQueue q;
    Result r;
    r.check = 0;
    g_cmp = 0;
    auto start = chrono::steady_clock::now();
    for (Task t : tasks) q.push(t);
    while (!q.empty()) r.check = r.check * 131 + q.pop().id;
    auto end = chrono::steady_clock::now();
    r.ms = chrono::duration<double, milli>(end - start).count();
    r.cmps = g_cmp;
    return r;
}

Result raceSorted(vector<Task>& tasks) {
    SortedLinkedList q;
    Result r;
    r.check = 0;
    g_cmp = 0;
    auto start = chrono::steady_clock::now();
    for (Task t : tasks) q.push(t);
    while (!q.empty()) r.check = r.check * 131 + q.pop().id;
    auto end = chrono::steady_clock::now();
    r.ms = chrono::duration<double, milli>(end - start).count();
    r.cmps = g_cmp;
    return r;
}

Result raceHeap(vector<Task>& tasks) {
    BinaryMaxHeap q;
    Result r;
    r.check = 0;
    g_cmp = 0;
    auto start = chrono::steady_clock::now();
    for (Task t : tasks) q.push(t);
    while (!q.empty()) r.check = r.check * 131 + q.pop().id;
    auto end = chrono::steady_clock::now();
    r.ms = chrono::duration<double, milli>(end - start).count();
    r.cmps = g_cmp;
    return r;
}

void speedRace() {
    cout << "\n1) 1,000 tasks   2) 5,000 tasks   3) 10,000 tasks\n";
    int choice = readInt("Choose size: ", 1, 3);
    int n = 1000;
    if (choice == 2) n = 5000;
    if (choice == 3) n = 10000;

    // Make n random tasks with priorities 1 to 10.
    mt19937 rng(2026);
    uniform_int_distribution<int> dist(1, 10);
    vector<Task> tasks;
    for (int i = 0; i < n; i++) {
        Task t;
        t.id = i + 1;
        t.name = "T" + to_string(i + 1);
        t.priority = dist(rng);
        t.arrivalOrder = i;
        tasks.push_back(t);
    }

    cout << "Racing " << n << " tasks...\n";
    Result a = raceUnsorted(tasks);
    Result b = raceSorted(tasks);
    Result c = raceHeap(tasks);

    double biggest = a.ms;
    if (b.ms > biggest) biggest = b.ms;
    if (c.ms > biggest) biggest = c.ms;

    cout << fixed << setprecision(2);
    cout << "\nSPEED RACE: " << n << " tasks (insert all, then execute all)\n";
    cout << "--------------------------------------------------------\n";
    cout << left << setw(15) << "Unsorted scan";
    printBar(a.ms, biggest);
    cout << " " << a.ms << " ms (" << a.cmps << " comparisons)\n";
    cout << left << setw(15) << "Sorted list";
    printBar(b.ms, biggest);
    cout << " " << b.ms << " ms (" << b.cmps << " comparisons)\n";
    cout << left << setw(15) << "Max heap";
    printBar(c.ms, biggest);
    cout << " " << c.ms << " ms (" << c.cmps << " comparisons)\n";
    cout << "--------------------------------------------------------\n";

    // Find the winner (smallest time).
    string winner = "Unsorted scan";
    double fastest = a.ms;
    if (b.ms < fastest) { fastest = b.ms; winner = "Sorted list"; }
    if (c.ms < fastest) { fastest = c.ms; winner = "Max heap"; }
    cout << "WINNER: " << winner << "\n";
    cout << "Max heap is " << setprecision(1) << a.ms / c.ms
         << "x faster than Unsorted scan and "
         << b.ms / c.ms << "x faster than Sorted list.\n";

    // If all three executed tasks in the same order, the fingerprints match.
    if (a.check == b.check && b.check == c.check)
        cout << "All three gave the same execution order: YES\n";
    else
        cout << "All three gave the same execution order: NO\n";
}

// ============ MAIN: just the menu ============
int main() {
    while (true) {
        cout << "\n========== INTELLIGENT TASK SCHEDULER ==========\n";
        cout << "Pending tasks: " << pending.size() << "\n";
        cout << "1. Add task\n";
        cout << "2. Show tasks (arrival order vs run order)\n";
        cout << "3. Execute next task\n";
        cout << "4. Execute ALL tasks\n";
        cout << "5. Scoreboard (which technique is best?)\n";
        cout << "6. Speed race\n";
        cout << "0. Exit\n";
        int choice = readInt("Choice: ", 0, 6);

        if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }
        else if (choice == 1) {
            string name;
            cout << "Task name: ";
            getline(cin, name);
            if (name == "") {
                cout << "Name cannot be empty.\n";
            } else {
                int p = readInt("Priority (1-10): ", 1, 10);
                addTask(name, p);
            }
        }
        else if (choice == 2) {
            showTasks();
        }
        else if (choice == 3) {
            executeNext();
            showHistory();
        }
        else if (choice == 4) {
            while (!pending.empty()) executeNext();
            showHistory();
        }
        else if (choice == 5) {
            scoreboard();
        }
        else if (choice == 6) {
            speedRace();
        }
    }
    return 0;
} 