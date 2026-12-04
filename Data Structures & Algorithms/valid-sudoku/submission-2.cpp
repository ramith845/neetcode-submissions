class Solution {
   public:
    bool isValidSudoku(vector<vector<char>>& board) {
    array<unordered_set<char>, 9> rows, cols, boxes;

    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            char ch = board[r][c];
            if (ch == '.') continue;

            int b = (r / 3) * 3 + c / 3;   // box index 0..8

            if (!rows[r].insert(ch).second ||
                !cols[c].insert(ch).second ||
                !boxes[b].insert(ch).second)
                return false;
        }
    }
    return true;
}
};
