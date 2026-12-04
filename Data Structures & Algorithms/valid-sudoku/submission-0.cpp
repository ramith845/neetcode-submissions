class Solution {
   public:
    bool isValidSudoku(vector<vector<char>>& board) {
        for (auto row : board) {
            std::unordered_set<int> row_set;
            for (auto ch : row) {
                if (ch == '.') continue;
                if (row_set.count(ch)) return false;
                row_set.insert(ch);
            }
            row_set.clear();
        }

        size_t n = board.size();
        for (size_t i = 0; i < n; ++i) {
            std::vector<char> col;
            std::for_each(board.begin(), board.end(),
                          [&](std::vector<char> row) { col.push_back(row[i]); });
            std::unordered_set<int> col_set;
            for (auto ch : col) {
                if (ch == '.') continue;
                if (col_set.count(ch)) return false;
                col_set.insert(ch);
            }
            col_set.clear();
        }

        for (size_t block = 0; block < n; ++block) {
            std::unordered_set<char> block_set;
            for (size_t i = 0; i < n; i++) {
                size_t col = (i) % 3 + (block) % 3 * 3;
                size_t row = i / 3 + (block / 3) * 3;
                if (board[row][col] == '.') continue;
                if (!block_set.insert(board[row][col]).second) return false;
            }
            block_set.clear();
        }

        return true;
    }
};
