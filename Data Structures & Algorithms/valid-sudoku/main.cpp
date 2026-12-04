// Local test driver. The build tasks #include the selected solution file before this file,
// so `Solution` is already in scope (std headers + ListNode/TreeNode come from .vscode/neetcode.h).

using Board = vector<vector<char>>;

struct TestCase {
    string name;
    Board board;
    bool expected;
};

// Builds a 9x9 board from 9 row strings ('.' = empty cell).
Board makeBoard(const vector<string>& rows) {
    Board b;
    for (const auto& r : rows) b.emplace_back(r.begin(), r.end());
    return b;
}

void printBoard(const Board& b) {
    for (const auto& row : b) {
        cout << "  ";
        for (char c : row) cout << c << ' ';
        cout << '\n';
    }
}

int main() {
    Solution sol;

    vector<TestCase> tests = {
        {"valid, partially filled",
         makeBoard({"53..7....",
                    "6..195...",
                    ".98....6.",
                    "8...6...3",
                    "4..8.3..1",
                    "7...2...6",
                    ".6....28.",
                    "...419..5",
                    "....8..79"}),
         true},
        {"valid, empty board",
         makeBoard({".........", ".........", ".........",
                    ".........", ".........", ".........",
                    ".........", ".........", "........."}),
         true},
        {"valid, fully solved",
         makeBoard({"534678912",
                    "672195348",
                    "198342567",
                    "859761423",
                    "426853791",
                    "713924856",
                    "961537284",
                    "287419635",
                    "345286179"}),
         true},
        {"invalid, duplicate in a row",
         makeBoard({"55.......",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    "........."}),
         false},
        {"invalid, duplicate in a column",
         makeBoard({"5........",
                    ".........",
                    ".........",
                    ".........",
                    "5........",
                    ".........",
                    ".........",
                    ".........",
                    "........."}),
         false},
        {"invalid, duplicate in a 3x3 box only",
         makeBoard({"5........",
                    ".5.......",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    "........."}),
         false},
        {"invalid, duplicate in bottom-right box",
         makeBoard({".........",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    ".........",
                    "......9..",
                    ".........",
                    ".......9."}),
         false},
        {"valid, same digit in different rows/cols/boxes",
         makeBoard({"1........",
                    "...1.....",
                    "......1..",
                    ".1.......",
                    "....1....",
                    ".......1.",
                    "..1......",
                    ".....1...",
                    "........1"}),
         true},
    };

    int passed = 0;
    for (const auto& t : tests) {
        Board input = t.board;  // solution takes a non-const reference
        bool res = sol.isValidSudoku(input);

        bool ok = res == t.expected;
        passed += ok;

        cout << t.name << '\n';
        printBoard(t.board);
        cout << "output:   " << boolalpha << res << '\n'
             << "expected: " << t.expected << '\n'
             << (ok ? "PASS" : "FAIL") << "\n\n";
    }
    cout << passed << '/' << tests.size() << " passed\n";
}
