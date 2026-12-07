// Local test driver. The build tasks #include the selected submission-N.cpp before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

struct TestCase {
    vector<int> nums;
    int target;
};

// A result is correct if it is two distinct, in-range indices (smaller first) whose values sum to target.
bool isValid(const vector<int>& nums, int target, const vector<int>& res) {
    if (res.size() != 2) return false;
    int i = res[0], j = res[1];
    if (i < 0 || j < 0 || i >= (int)nums.size() || j >= (int)nums.size()) return false;
    if (i >= j) return false;
    return nums[i] + nums[j] == target;
}

int main() {
    Solution sol;

    vector<TestCase> tests = {
        {{3, 4, 5, 6}, 7},               // [0, 1]
        {{4, 5, 6}, 10},                 // [0, 2]
        {{5, 5}, 10},                    // duplicates, only two elements
        {{2, 7, 11, 15}, 9},             // classic example
        {{3, 3}, 6},                     // same value twice
        {{3, 2, 4}, 6},                  // must not reuse the same element (3 + 3)
        {{-1, -2, -3, -4, -5}, -8},      // all negative
        {{-3, 4, 3, 90}, 0},             // negative and positive cancel
        {{0, 4, 3, 0}, 0},               // zeros
        {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 19},  // answer at the end
        {{10, 9, 8, 7, 6, 5, 4, 3, 2, 1}, 3},   // answer at the end, reversed
        {{1000000000, 294967296, 1, 2}, 1294967296},  // large values near int range
    };

    int passed = 0;
    for (const auto& t : tests) {
        vector<int> input = t.nums;
        vector<int> res = sol.twoSum(input, t.target);

        bool ok = isValid(t.nums, t.target, res);
        passed += ok;

        cout << "nums:   " << t.nums << ", target = " << t.target << '\n'
             << "output: " << res << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
