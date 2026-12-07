// Local test driver. The build tasks #include the selected submission-N.cpp before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

struct TestCase {
    vector<int> nums;
    int expected;
};

int main() {
    Solution sol;

    vector<TestCase> tests = {
        {{2, 20, 4, 10, 3, 4, 5}, 4},            // 2,3,4,5
        {{0, 3, 2, 5, 4, 6, 1, 1}, 7},           // 0..6, with a duplicate
        {{100, 4, 200, 1, 3, 2}, 4},             // 1,2,3,4
        {{}, 0},                                 // empty
        {{1}, 1},                                // single element
        {{1, 1, 1, 1}, 1},                       // all duplicates
        {{1, 3, 5, 7}, 1},                       // no two consecutive
        {{5, 4, 3, 2, 1}, 5},                    // reverse sorted, whole list
        {{-1, -2, -3, 5}, 3},                    // negative run
        {{-2, -1, 0, 1, 2}, 5},                  // run crossing zero
        {{9, 1, 4, 7, 3, -1, 0, 5, 8, -1, 6}, 7},  // 3..9 beats -1,0,1
        {{10, 11, 12, 1, 2, 3, 4}, 4},           // two runs, the later one is longer
    };

    int passed = 0;
    for (const auto& t : tests) {
        vector<int> input = t.nums;
        int res = sol.longestConsecutive(input);

        bool ok = res == t.expected;
        passed += ok;

        cout << "nums:     " << t.nums << '\n'
             << "output:   " << res << '\n'
             << "expected: " << t.expected << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
