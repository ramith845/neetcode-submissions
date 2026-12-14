// Local test driver. The build tasks #include the selected submission-N.cpp before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

struct TestCase {
    string s;
    int expected;  // length of the longest substring with no repeated characters
};

int main() {
    Solution sol;

    vector<TestCase> tests = {
        {"zxyzxyz", 3},                  // NeetCode example
        {"xxxx", 1},                     // NeetCode example
        {"abcabcbb", 3},                 // classic example
        {"bbbbb", 1},                    // all the same
        {"pwwkew", 3},                   // answer is a substring, not a subsequence
        {"", 0},                         // empty string
        {"a", 1},                        // single character
        {"ab", 2},                       // two distinct characters
        {"aab", 2},                      // duplicate at the start
        {"dvdf", 3},                     // window must shrink past the first duplicate
        {"abba", 2},                     // old duplicate outside the current window
        {"tmmzuxt", 5},                  // repeat of a character before the window start
        {"abcdef", 6},                   // all unique
        {"aaabcd", 4},                   // answer at the end
        {"abcddefg", 4},                 // answer split by a duplicate
        {" ", 1},                        // space character
        {"au", 2},                       // short unique
        {"cdd", 2},                      // duplicate at the end
        {"anviaj", 5},                   // repeat that is not adjacent
        {"abcabcabcd", 4},               // answer at the very end
        {"a b c a", 3},                  // spaces count as characters
        {"1231234", 4},                  // digits
        {"AaBb", 4},                     // case sensitive
        {"abcdeafghi", 9},               // repeat early, long run after it
    };

    int passed = 0;
    for (const auto& t : tests) {
        int res = sol.lengthOfLongestSubstring(t.s);

        bool ok = res == t.expected;
        passed += ok;

        cout << "s:        \"" << t.s << "\"\n"
             << "output:   " << res << '\n'
             << "expected: " << t.expected << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
