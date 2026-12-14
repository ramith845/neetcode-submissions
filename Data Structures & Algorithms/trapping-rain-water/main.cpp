// Local test driver. The build tasks #include the selected solution file before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

struct TestCase {
    vector<int> height;
    int expected;  // total units of trapped rain water
};

int main() {
    Solution sol;

    vector<TestCase> tests = {
        {{0, 2, 0, 3, 1, 0, 1, 3, 2, 1}, 9},           // NeetCode example
        {{4, 2, 0, 3, 2, 5}, 9},                       // classic example
        {{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6},     // classic example
        {{1}, 0},                                      // single bar
        {{1, 2}, 0},                                   // two bars
        {{3, 3, 3}, 0},                                // flat
        {{0, 0, 0}, 0},                                // all zeros
        {{1, 2, 3, 4, 5}, 0},                          // increasing
        {{5, 4, 3, 2, 1}, 0},                          // decreasing
        {{5, 0, 5}, 5},                                // single deep pit
        {{2, 0, 2}, 2},                                // single pit
        {{5, 0, 0, 0, 5}, 15},                         // wide flat pit
        {{3, 0, 1, 0, 3}, 8},                          // pit with a bump
        {{5, 2, 1, 2, 1, 5}, 14},                      // two sub-pits in one basin
        {{0, 3, 0, 0, 3, 0}, 6},                       // zero edges
        {{4, 1, 3, 1, 4}, 7},                          // bump in the middle
        {{2, 1, 0, 1, 2}, 4},                          // V shape
        {{0, 5, 0, 5, 0}, 5},                          // water only between the walls
        {{6, 4, 2, 0, 3, 2, 0, 3, 1, 4, 5, 3, 2, 7, 5, 3, 0, 1, 2, 1, 3, 4, 6, 8, 1, 3}, 83},  // longer mixed
    };

    int passed = 0;
    for (const auto& t : tests) {
        vector<int> input = t.height;
        int res = sol.trap(input);

        bool ok = res == t.expected;
        passed += ok;

        cout << "height:   " << t.height << '\n'
             << "output:   " << res << '\n'
             << "expected: " << t.expected << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
