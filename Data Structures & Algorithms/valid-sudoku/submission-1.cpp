class Solution {
   public:
    bool isValidSudoku(vector<vector<char>>& board) {
        for (const auto& row : board) {
            std::unordered_set<char> row_set;
            for (const auto& ch : row) {
                if (ch == '.') continue;
                if (!row_set.insert(ch).second) return false;
            }
        }

        size_t n = board.size();
        for (size_t col = 0; col < n; ++col) {
            std::unordered_set<int> col_set;
            for (size_t row = 0; row < n; ++row) {
                const char& c = board[row][col];
                if (c == '.') continue;
                if (!col_set.insert(c).second) return false;
            }
        }

        for (size_t block = 0; block < n; ++block) {
            std::unordered_set<char> block_set;
            for (size_t i = 0; i < n; i++) {
                size_t col = (i) % 3 + (block) % 3 * 3;
                size_t row = i / 3 + (block / 3) * 3;
                if (board[row][col] == '.') continue;
                if (!block_set.insert(board[row][col]).second) return false;
            }
        }

        return true;
    }
};
