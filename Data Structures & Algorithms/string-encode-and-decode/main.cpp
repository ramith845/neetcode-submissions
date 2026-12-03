// Local test driver. The build tasks #include the selected submission-N.cpp before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

// Round trip: decode(encode(strs)) must give back exactly strs.
int main() {
    Solution sol;

    vector<vector<string>> tests = {
        {"neet", "code", "love", "you"},
        {"we", "say", ":", "yes"},
        {"hello"},                         // single string
        {"a", "b", "c"},                   // single characters
        {"", "abc", ""},                   // empty strings mixed in
        {""},                              // only an empty string
        {"", ""},                          // several empty strings
        {},                                // empty list
        {"a#b", "c,d", "#", ","},          // delimiter characters inside the strings
        {"12,34", "5#", "#,#"},            // digits and delimiters together
        {"abcdefghijklmnopqrstuvwxyz", "x"},
        {"  spaces  ", "\ttab", "new\nline"},
    };

    int passed = 0;
    for (const auto& t : tests) {
        vector<string> input = t;
        string encoded = sol.encode(input);
        vector<string> decoded = sol.decode(encoded);

        bool ok = decoded == t;
        passed += ok;

        cout << "input:    " << t << '\n'
             << "encoded:  \"" << encoded << "\"\n"
             << "decoded:  " << decoded << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
