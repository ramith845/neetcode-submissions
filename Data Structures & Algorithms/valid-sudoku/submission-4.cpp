class Solution {
   public:
    bool isValidSudoku(vector<vector<char>>& board) {
        bool rows[9][9] = {}, cols[9][9] = {}, boxes[9][9] = {};

        for (size_t r = 0; r < 9; ++r) {
            for (size_t c = 0; c < 9; ++c) {
                char ch = board[r][c];
                if (ch == '.') continue;

                size_t d = ch - '1';              // digit 0..8
                size_t b = (r / 3) * 3 + c / 3;   // box 0..8

                if (rows[r][d] || cols[c][d] || boxes[b][d]) return false;
                rows[r][d] = cols[c][d] = boxes[b][d] = true;
            }
        }
        return true;
    }
};