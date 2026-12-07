// Local test driver. The build tasks #include the selected submission-N.cpp before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

struct TestCase {
    vector<int> numbers;  // sorted ascending
    int target;
    vector<int> expected;  // 1-indexed, {index1, index2} with index1 < index2
};

int main() {
    Solution sol;

    vector<TestCase> tests = {
        {{1, 2, 3, 4}, 3, {1, 2}},                  // NeetCode example
        {{2, 7, 11, 15}, 9, {1, 2}},                // classic example
        {{2, 3, 4}, 6, {1, 3}},                     // first and last
        {{-1, 0}, -1, {1, 2}},                      // minimum size, negative target
        {{5, 25, 75}, 100, {2, 3}},                 // answer at the end
        {{1, 3, 4, 5, 7, 10, 11}, 9, {3, 4}},       // middle pair
        {{-5, -3, 0, 2, 8}, -1, {2, 4}},            // negatives and positives
        {{-10, -4, -3, -1}, -5, {2, 4}},            // all negative
        {{0, 0, 3, 4}, 0, {1, 2}},                  // zeros
        {{3, 3}, 6, {1, 2}},                        // same value twice
        {{1, 2, 2, 5}, 6, {1, 4}},                  // duplicates in the middle
        {{-1000, -1, 0, 1, 1000}, 999, {2, 5}},     // value range limits
        {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 19, {9, 10}},  // answer at the very end
        {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 3, {1, 2}},    // answer at the very start
    };

    int passed = 0;
    for (const auto& t : tests) {
        vector<int> input = t.numbers;
        vector<int> res = sol.twoSum(input, t.target);

        bool ok = res == t.expected;
        passed += ok;

        cout << "numbers:  " << t.numbers << ", target = " << t.target << '\n'
             << "output:   " << res << '\n'
             << "expected: " << t.expected << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
