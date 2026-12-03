// Local test driver: push, siftDown, pop, heapify and top. Choose what runs with the flags below.
// Run it with priority-queue-impl.cpp as the active file: the build tasks #include it before
// this file (std headers come from .vscode/neetcode.h).
#ifdef __INTELLISENSE__
#include "priority-queue-impl.cpp"
#endif

#include <csignal>

// Windows API, declared here to avoid pulling in all of <windows.h>.
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();

// Test-only access to the private m_heap. C++ permits naming a private member in an explicit
// template instantiation, so your class needs no changes.
struct HeapTag {
    friend vector<int> my::priority_queue::* heapMember(HeapTag);
};
template <auto Member>
struct ExposeHeap {
    friend vector<int> my::priority_queue::* heapMember(HeapTag) { return Member; }
};
template struct ExposeHeap<&my::priority_queue::m_heap>;

// The same trick for the private siftDown.
struct SiftDownTag {
    friend auto siftDownMember(SiftDownTag);
};
template <auto Member>
struct ExposeSiftDown {
    friend auto siftDownMember(SiftDownTag) { return Member; }
};
template struct ExposeSiftDown<&my::priority_queue::siftDown>;

namespace {

constexpr bool kRunPush = true;
constexpr bool kRunSiftDown = true;
constexpr bool kRunPop = true;
constexpr bool kRunHeapify = true;
constexpr bool kRunTop = true;

constexpr int kTimeoutSeconds = 3;

// What is running right now, so a crash or a hang can be reported.
char g_context[512] = "startup";
atomic<unsigned> g_progress{0};
atomic<bool> g_done{false};

void setContext(const string& s) {
    snprintf(g_context, sizeof g_context, "%s", s.c_str());
    ++g_progress;
}

void onCrash(int sig) {
    printf("\nCRASH (signal %d) during: %s\n", sig, g_context);
    fflush(stdout);
    _Exit(2);
}

// Ends the program if no new step starts for kTimeoutSeconds.
void watchdog() {
    unsigned last = g_progress;
    auto since = chrono::steady_clock::now();
    while (!g_done) {
        this_thread::sleep_for(chrono::milliseconds(50));
        if (g_progress != last) {
            last = g_progress;
            since = chrono::steady_clock::now();
        } else if (!IsDebuggerPresent() &&  // no time limit while you step through with F5
                   chrono::steady_clock::now() - since > chrono::seconds(kTimeoutSeconds)) {
            printf("\nTIMEOUT (> %d s) during: %s\n", kTimeoutSeconds, g_context);
            fflush(stdout);
            _Exit(3);
        }
    }
}

// Long vectors are shortened so failures stay readable.
string show(const vector<int>& v) {
    constexpr size_t kMax = 20;
    string s = "[";
    for (size_t i = 0; i < v.size() && i < kMax; i++) s += (i ? ", " : "") + to_string(v[i]);
    if (v.size() > kMax) s += ", ... (" + to_string(v.size()) + " total)";
    return s + "]";
}

// Returns an empty string if the queue is a valid heap holding exactly `expected` (any order).
string validate(my::priority_queue& q, const vector<int>& expected) {
    const vector<int>& heap = q.*heapMember(HeapTag{});

    if (q.getSize() != expected.size())
        return "getSize() is " + to_string(q.getSize()) + ", expected " +
               to_string(expected.size());
    if (q.isEmpty() != expected.empty())
        return string("isEmpty() is ") + (q.isEmpty() ? "true" : "false");

    // Min-heap property: no child is smaller than its parent.
    for (size_t i = 1; i < heap.size(); i++) {
        const size_t p = (i - 1) / 2;
        if (heap[i] < heap[p])
            return "heap order broken: parent heap[" + to_string(p) + "]=" + to_string(heap[p]) +
                   " > child heap[" + to_string(i) + "]=" + to_string(heap[i]);
    }

    // No values lost, copied, or changed.
    vector<int> a = heap, b = expected;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    if (a != b) return "heap does not hold the expected values";

    return "";
}

int g_passed = 0;
int g_total = 0;

void startTest(const string& name) {
    g_total++;
    printf("RUN   %s\n", name.c_str());
    fflush(stdout);
}

void passTest(const string& name) {
    g_passed++;
    printf("PASS  %s\n\n", name.c_str());
}

vector<int> randomValues(size_t n, int lo, int hi, unsigned seed) {
    mt19937 rng(seed);  // fixed seed: failures reproduce
    uniform_int_distribution<int> dist(lo, hi);
    vector<int> v(n);
    for (int& x : v) x = dist(rng);
    return v;
}

// A random valid min-heap: every child is its parent plus 0..5 (so duplicates are common).
vector<int> randomHeap(size_t n, mt19937& rng) {
    uniform_int_distribution<int> step(0, 5);
    vector<int> v(n);
    for (size_t i = 0; i < n; i++) v[i] = (i ? v[(i - 1) / 2] : 0) + step(rng);
    return v;
}

// ---- push --------------------------------------------------------------------------------

// Pushes `values` one at a time. With checkEveryStep off, only the final state is validated.
void testPush(const string& name, const vector<int>& values, bool checkEveryStep = true) {
    startTest(name);

    my::priority_queue q;
    vector<int> pushed;

    for (size_t i = 0; i < values.size(); i++) {
        setContext(name + ": push #" + to_string(i + 1) + " (value " + to_string(values[i]) + ")");

        int value = values[i];
        q.push(value);
        pushed.push_back(values[i]);

        if (!checkEveryStep && i + 1 != values.size()) continue;

        const string error = validate(q, pushed);
        if (!error.empty()) {
            printf("FAIL  %s, after push #%zu (value %d)\n", name.c_str(), i + 1, values[i]);
            printf("      %s\n", error.c_str());
            printf("      pushed: %s\n", show(pushed).c_str());
            printf("      heap:   %s\n\n", show(q.*heapMember(HeapTag{})).c_str());
            return;
        }
    }

    passTest(name);
}

void runPushTests() {
    printf("=== push ===\n\n");

    startTest("new queue is empty");
    setContext("new queue is empty");
    {
        my::priority_queue q;
        const string error = validate(q, {});
        if (error.empty())
            passTest("new queue is empty");
        else
            printf("FAIL  new queue is empty: %s\n\n", error.c_str());
    }

    testPush("single value", {7});
    testPush("two values, already in order", {1, 2});
    testPush("two values, new minimum", {2, 1});
    testPush("example from PROBLEM.md", {5, 3, 8, 1});
    testPush("ascending", {1, 2, 3, 4, 5, 6, 7, 8});
    testPush("descending", {8, 7, 6, 5, 4, 3, 2, 1});
    testPush("new value stops partway up", {10, 20, 30, 40, 50, 15});
    testPush("duplicates", {4, 2, 4, 1, 2, 1, 4});
    testPush("all equal", {3, 3, 3, 3, 3});
    testPush("constraint limits", {1000000000, 0, 1000000000, 0});
    testPush("random, 200 small values", randomValues(200, 0, 20, 1));
    testPush("random, 1000 values", randomValues(1000, 0, 1000000000, 2));
    testPush("large, 100000 random values", randomValues(100000, 0, 1000000000, 3), false);
}

// ---- siftDown ----------------------------------------------------------------------------

// True if index i is `root` or below it.
bool inSubtree(size_t i, size_t root) {
    while (i > root) i = (i - 1) / 2;
    return i == root;
}

// Loads `input` straight into the heap (no push involved), calls siftDown(start) once, and checks
// the result. `input` must be a valid min-heap everywhere except possibly at `start`, which may be
// larger than its children. Prints only on failure.
bool checkSiftDown(const string& name, const vector<int>& input, size_t start) {
    setContext(name + ": siftDown(" + to_string(start) + ") on " + show(input));

    my::priority_queue q;
    vector<int>& heap = q.*heapMember(HeapTag{});
    heap = input;

    (q.*siftDownMember(SiftDownTag{}))(start);

    string error = validate(q, input);
    for (size_t i = 0; error.empty() && i < input.size(); i++)
        if (!inSubtree(i, start) && heap[i] != input[i])
            error = "heap[" + to_string(i) + "] changed, but it is not under index " +
                    to_string(start);

    if (error.empty()) return true;

    printf("FAIL  %s: siftDown(%zu)\n", name.c_str(), start);
    printf("      %s\n", error.c_str());
    printf("      before: %s\n", show(input).c_str());
    printf("      after:  %s\n\n", show(heap).c_str());
    return false;
}

void testSiftDown(const string& name, const vector<int>& input, size_t start = 0) {
    startTest(name);
    if (checkSiftDown(name, input, start)) passTest(name);
}

// Many random heaps, each with one element made too large. Stops at the first failure.
void testSiftDownRandom(const string& name, bool anyStart) {
    startTest(name);
    mt19937 rng(anyStart ? 5 : 4);

    for (size_t n = 1; n <= 64; n++) {
        for (int trial = 0; trial < 50; trial++) {
            vector<int> heap = randomHeap(n, rng);
            const size_t start = anyStart ? rng() % n : 0;
            // Only raise the value, so the order above `start` stays valid.
            heap[start] += static_cast<int>(rng() % 40);

            if (!checkSiftDown(name + " (size " + to_string(n) + ")", heap, start)) return;
        }
    }

    passTest(name);
}

void runSiftDownTests() {
    printf("=== siftDown ===\n\n");

    testSiftDown("single value", {7});
    testSiftDown("two values, already in order", {1, 2});
    testSiftDown("only a left child", {5, 2});
    testSiftDown("left child is smaller", {9, 2, 3});
    testSiftDown("right child is smaller", {9, 3, 2});
    testSiftDown("root already smallest", {1, 3, 2, 7, 4, 5});
    testSiftDown("children are equal", {5, 2, 2});
    testSiftDown("root equals a child", {2, 2, 3});
    testSiftDown("all equal", {3, 3, 3, 3, 3, 3});
    testSiftDown("stops partway down", {5, 2, 3, 6, 7, 8, 9});
    testSiftDown("goes to the bottom, leftward", {20, 2, 5, 3, 4, 8, 9});
    testSiftDown("goes to the bottom, rightward", {20, 5, 2, 9, 8, 4, 3});
    testSiftDown("deeper node with only a left child", {10, 5, 2, 9, 8, 4});
    testSiftDown("size 4", {9, 1, 2, 3});
    testSiftDown("size 8", {30, 1, 2, 3, 4, 5, 6, 7});
    testSiftDown("size 15, full tree", {30, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14});
    testSiftDown("size 16", {30, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15});
    testSiftDown("start at index 1", {1, 9, 2, 3, 4, 5, 6}, 1);
    testSiftDown("start at index 2", {1, 2, 9, 5, 6, 3, 4}, 2);
    testSiftDown("start at a leaf", {1, 2, 3}, 2);

    testSiftDownRandom("random heaps, start at the root", false);
    testSiftDownRandom("random heaps, start anywhere", true);
}

// ---- pop ---------------------------------------------------------------------------------

// Calls pop() once and checks it against `remaining`, the values that should be in the queue.
// Prints only on failure.
bool checkPop(const string& name, my::priority_queue& q, vector<int>& remaining) {
    const vector<int> before = q.*heapMember(HeapTag{});
    setContext(name + ": pop() on " + show(before));

    int want = -1;
    if (!remaining.empty()) {
        const auto smallest = min_element(remaining.begin(), remaining.end());
        want = *smallest;
        remaining.erase(smallest);
    }

    const int got = q.pop();

    string error;
    if (got != want)
        error = "pop() returned " + to_string(got) + ", expected " + to_string(want);
    else
        error = validate(q, remaining);

    if (error.empty()) return true;

    printf("FAIL  %s\n", name.c_str());
    printf("      %s\n", error.c_str());
    printf("      before: %s\n", show(before).c_str());
    printf("      after:  %s\n\n", show(q.*heapMember(HeapTag{})).c_str());
    return false;
}

// Loads a valid heap straight into the queue (no push involved), pops until empty, then pops
// once more.
void testPop(const string& name, const vector<int>& heap) {
    startTest(name);

    my::priority_queue q;
    q.*heapMember(HeapTag{}) = heap;
    vector<int> remaining = heap;

    for (size_t i = 0; i <= heap.size(); i++)
        if (!checkPop(name, q, remaining)) return;

    passTest(name);
}

// Random mix of push and pop, starting from an empty queue.
void testPushPopMix(const string& name) {
    startTest(name);

    mt19937 rng(6);
    my::priority_queue q;
    vector<int> remaining;

    for (int step = 0; step < 5000; step++) {
        if (rng() % 2) {
            int value = static_cast<int>(rng() % 30);
            setContext(name + ": push(" + to_string(value) + ")");
            remaining.push_back(value);
            q.push(value);

            const string error = validate(q, remaining);
            if (!error.empty()) {
                printf("FAIL  %s: after push (this one is in push, not pop)\n", name.c_str());
                printf("      %s\n\n", error.c_str());
                return;
            }
        } else if (!checkPop(name, q, remaining)) {
            return;
        }
    }

    passTest(name);
}

// 100000 pops. Checks only return values and size, so a slow pop shows up as a TIMEOUT.
void testPopLarge(const string& name) {
    startTest(name);

    vector<int> sorted = randomValues(100000, 0, 1000000000, 7);
    sort(sorted.begin(), sorted.end());  // a sorted array is a valid min-heap

    my::priority_queue q;
    q.*heapMember(HeapTag{}) = sorted;

    for (size_t i = 0; i < sorted.size(); i++) {
        if (i % 1000 == 0) setContext(name + ": around pop #" + to_string(i + 1));

        const int got = q.pop();
        if (got != sorted[i] || q.getSize() != sorted.size() - i - 1) {
            printf("FAIL  %s: pop #%zu returned %d (expected %d), getSize() is %zu\n\n",
                   name.c_str(), i + 1, got, sorted[i], static_cast<size_t>(q.getSize()));
            return;
        }
    }

    passTest(name);
}

void runPopTests() {
    printf("=== pop ===\n\n");

    testPop("empty queue", {});
    testPop("single value", {7});
    testPop("two values", {1, 2});
    testPop("three values", {1, 3, 2});
    testPop("walkthrough example", {1, 3, 2, 7, 4, 5});
    testPop("duplicates", {1, 1, 2, 4, 2, 4, 4});
    testPop("all equal", {3, 3, 3, 3, 3});
    testPop("constraint limits", {0, 0, 1000000000, 1000000000});
    testPop("size 15, full tree", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15});
    testPop("size 16", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16});

    mt19937 rng(8);
    testPop("random heap, 100 values", randomHeap(100, rng));

    testPushPopMix("random mix of push and pop");
    testPopLarge("large, 100000 pops");
}

// ---- heapify -----------------------------------------------------------------------------

// Calls q.heapify(nums) and checks that the queue is then a valid heap holding exactly `nums`.
// Prints only on failure.
bool checkHeapify(const string& name, my::priority_queue& q, const vector<int>& nums) {
    const vector<int> before = q.*heapMember(HeapTag{});
    setContext(name + ": heapify(" + show(nums) + ")");

    vector<int> argument = nums;
    q.heapify(argument);

    string error;
    if (argument != nums)
        error = "heapify changed its input";
    else
        error = validate(q, nums);

    if (error.empty()) return true;

    printf("FAIL  %s\n", name.c_str());
    printf("      %s\n", error.c_str());
    if (!before.empty()) printf("      old heap: %s\n", show(before).c_str());
    printf("      input:    %s\n", show(nums).c_str());
    printf("      heap:     %s\n\n", show(q.*heapMember(HeapTag{})).c_str());
    return false;
}

// heapify on a new queue.
void testHeapify(const string& name, const vector<int>& nums) {
    startTest(name);
    my::priority_queue q;
    if (checkHeapify(name, q, nums)) passTest(name);
}

// heapify on a queue that already holds `old` (loaded straight into m_heap).
void testHeapifyReplace(const string& name, const vector<int>& old, const vector<int>& nums) {
    startTest(name);
    my::priority_queue q;
    q.*heapMember(HeapTag{}) = old;
    if (checkHeapify(name, q, nums)) passTest(name);
}

// Every size from 1 to 64, with descending input and several random inputs.
// Stops at the first failure.
void testHeapifyAllSizes(const string& name) {
    startTest(name);

    for (size_t n = 1; n <= 64; n++) {
        const string label = name + " (size " + to_string(n) + ")";

        vector<int> descending(n);
        for (size_t i = 0; i < n; i++) descending[i] = static_cast<int>(n - i);

        my::priority_queue first;
        if (!checkHeapify(label, first, descending)) return;

        for (unsigned trial = 0; trial < 50; trial++) {
            my::priority_queue q;
            const auto nums = randomValues(n, 0, trial % 2 ? 5 : 1000, 1000 * n + trial);
            if (!checkHeapify(label, q, nums)) return;
        }
    }

    passTest(name);
}

// heapify, then pop everything: the values must come out in sorted order.
void testHeapifyThenPop(const string& name, const vector<int>& nums) {
    startTest(name);

    my::priority_queue q;
    if (!checkHeapify(name, q, nums)) return;

    vector<int> remaining = nums;
    for (size_t i = 0; i <= nums.size(); i++)
        if (!checkPop(name, q, remaining)) return;

    passTest(name);
}

void runHeapifyTests() {
    printf("=== heapify ===\n\n");

    testHeapify("single value", {7});
    testHeapify("two values, already in order", {1, 2});
    testHeapify("two values, reversed", {2, 1});
    testHeapify("three values, smallest last", {3, 2, 1});
    testHeapify("example from PROBLEM.md", {9, 4, 7, 1, 4, 2});
    testHeapify("already sorted", {1, 2, 3, 4, 5, 6, 7, 8});
    testHeapify("reverse sorted", {8, 7, 6, 5, 4, 3, 2, 1});
    testHeapify("smallest value in the last position", {2, 3, 4, 5, 6, 7, 8, 9, 10, 1});
    testHeapify("only the root is out of place", {20, 2, 5, 3, 4, 8, 9});
    testHeapify("duplicates", {4, 2, 4, 1, 2, 1, 4});
    testHeapify("all equal", {3, 3, 3, 3, 3});
    testHeapify("constraint limits", {1000000000, 0, 1000000000, 0});
    testHeapify("empty list", {});

    testHeapifyAllSizes("every size from 1 to 64");

    testHeapifyReplace("replaces old values, longer list", {1, 2, 3}, {9, 8, 7, 6, 5});
    testHeapifyReplace("replaces old values, shorter list", {1, 2, 3, 4, 5}, {9, 8});
    testHeapifyReplace("replaces old values with an empty list", {1, 2, 3}, {});

    startTest("heapify called twice");
    {
        my::priority_queue q;
        if (checkHeapify("heapify called twice", q, {5, 4, 3, 2, 1}) &&
            checkHeapify("heapify called twice", q, {60, 50, 40}))
            passTest("heapify called twice");
    }

    testHeapifyThenPop("heapify, then pop everything", randomValues(500, 0, 100, 9));

    testHeapify("large, 100000 values descending", [] {
        vector<int> v(100000);
        for (int i = 0; i < 100000; i++) v[i] = 100000 - i;
        return v;
    }());
    testHeapify("large, 100000 random values", randomValues(100000, 0, 1000000000, 10));
}

// ---- top ---------------------------------------------------------------------------------

// Calls top() once and checks that it returns the smallest of `expected` (-1 if there are none)
// and leaves the heap exactly as it was. Prints only on failure.
bool checkTop(const string& name, my::priority_queue& q, const vector<int>& expected) {
    const vector<int> before = q.*heapMember(HeapTag{});
    setContext(name + ": top() on " + show(before));

    const int want = expected.empty() ? -1 : *min_element(expected.begin(), expected.end());
    const int got = q.top();

    string error;
    if (got != want)
        error = "top() returned " + to_string(got) + ", expected " + to_string(want);
    else if (q.*heapMember(HeapTag{}) != before)
        error = "top() changed the heap";

    if (error.empty()) return true;

    printf("FAIL  %s\n", name.c_str());
    printf("      %s\n", error.c_str());
    printf("      before: %s\n", show(before).c_str());
    printf("      after:  %s\n\n", show(q.*heapMember(HeapTag{})).c_str());
    return false;
}

// Loads a valid heap straight into the queue and calls top() twice.
void testTop(const string& name, const vector<int>& heap) {
    startTest(name);

    my::priority_queue q;
    q.*heapMember(HeapTag{}) = heap;

    if (checkTop(name, q, heap) && checkTop(name, q, heap)) passTest(name);
}

// Random mix of push and pop, calling top() after each one while the queue has values.
void testTopMix(const string& name) {
    startTest(name);

    mt19937 rng(11);
    my::priority_queue q;
    vector<int> remaining;

    for (int step = 0; step < 5000; step++) {
        if (remaining.empty() || rng() % 2) {
            int value = static_cast<int>(rng() % 30);
            setContext(name + ": push(" + to_string(value) + ")");
            remaining.push_back(value);
            q.push(value);
        } else if (!checkPop(name, q, remaining)) {
            return;
        }

        if (!remaining.empty() && !checkTop(name, q, remaining)) return;
    }

    passTest(name);
}

void runTopTests() {
    printf("=== top ===\n\n");

    testTop("top: single value", {7});
    testTop("top: several values", {1, 3, 2, 7, 4, 5});
    testTop("top: duplicate minimum", {2, 2, 2, 5, 3});
    testTop("top: smallest allowed value", {0, 1000000000});
    testTop("top: largest allowed value", {1000000000});

    startTest("top: after heapify");
    {
        my::priority_queue q;
        const vector<int> nums = {9, 4, 7, 1, 4, 2};
        if (checkHeapify("top: after heapify", q, nums) &&
            checkTop("top: after heapify", q, nums))
            passTest("top: after heapify");
    }

    testTopMix("top: random mix with push and pop");

    // Empty cases come last: a crash here ends the run after everything else has been tested.
    testTop("top: new, empty queue", {});

    startTest("top: after popping the only value");
    {
        my::priority_queue q;
        q.*heapMember(HeapTag{}) = {5};
        vector<int> remaining = {5};
        if (checkPop("top: after popping the only value", q, remaining) &&
            checkTop("top: after popping the only value", q, remaining))
            passTest("top: after popping the only value");
    }
}

}  // namespace

int main() {
    signal(SIGSEGV, onCrash);
    signal(SIGABRT, onCrash);
    thread timer(watchdog);

    if (kRunPush) runPushTests();
    if (kRunSiftDown) runSiftDownTests();
    if (kRunPop) runPopTests();
    if (kRunHeapify) runHeapifyTests();
    if (kRunTop) runTopTests();

    g_done = true;
    timer.join();

    printf("%d / %d passed\n", g_passed, g_total);
    return g_passed == g_total ? 0 : 1;
}
