// Local test driver. The build tasks #include the selected solution file before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

struct TestCase {
    vector<int> prices;
    int expected;  // max profit from one buy followed by one later sell, 0 if none
};

int main() {
    Solution sol;

    vector<TestCase> tests = {
        {{10, 1, 5, 6, 7, 1}, 6},                      // NeetCode example
        {{10, 8, 7, 5, 2}, 0},                         // NeetCode example, only decreasing
        {{7, 1, 5, 3, 6, 4}, 5},                       // classic example
        {{7, 6, 4, 3, 1}, 0},                          // classic example, no profit
        {{1}, 0},                                      // single day
        {{1, 2}, 1},                                   // two days, profit
        {{2, 1}, 0},                                   // two days, loss
        {{3, 3, 3}, 0},                                // flat
        {{1, 2, 3, 4, 5}, 4},                          // increasing
        {{5, 4, 3, 2, 1}, 0},                          // decreasing
        {{2, 4, 1}, 2},                                // min comes after the best sell
        {{3, 2, 6, 5, 0, 3}, 4},                       // global min at the end is useless
        {{2, 1, 4}, 3},                                // min in the middle
        {{1, 4, 2, 7}, 6},                             // best pair spans a dip
        {{9, 1, 2, 3, 10, 0, 4}, 9},                   // later min after the peak
        {{0, 0, 0, 5}, 5},                             // zero prices
        {{4, 4, 4, 4, 5}, 1},                          // duplicate minimums
        {{2, 10, 1, 4}, 8},                            // peak before the global min
        {{10000, 0, 10000}, 10000},                    // value range limits
        {{6, 1, 3, 2, 4, 7}, 6},                       // answer at the very end
    };

    int passed = 0;
    for (const auto& t : tests) {
        vector<int> input = t.prices;
        int res = sol.maxProfit(input);

        bool ok = res == t.expected;
        passed += ok;

        cout << "prices:   " << t.prices << '\n'
             << "output:   " << res << '\n'
             << "expected: " << t.expected << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
