class Solution {
    static constexpr char EMPTY = '.';
    static constexpr char QUEEN = 'Q';

   public:
    vector<vector<string>> solveNQueens(int n) {
        // Use 3 sets to track occupied positions
        std::set<int> col;
        std::set<int> pos_diag;  // constant pos idx value -> r + c
        std::set<int> neg_diag;  // constant neg idx value -> r - c

        std::vector<std::vector<std::string>> res;
        res.reserve(n);

        std::vector<std::string> board(n, std::string(n, EMPTY));

        // Backtracking with recursive DFS
        auto backtrack = [&](auto&& self, int r) -> void {
            // Base case -> Reached last row -> compile result
            if (r == n) {
                res.push_back(board);
                return;
            }

            // Iteratively try every cell position in row
            for (int c = 0; c < n; ++c) {
                // Ensure position is not already taken
                if (col.contains(c) || pos_diag.contains(r + c) || neg_diag.contains(r - c))
                    continue;

                // Update sets and mark position with new Queen
                col.insert(c);
                pos_diag.insert(r + c);
                neg_diag.insert(r - c);
                board[r][c] = QUEEN;

                // Recursive backtracking
                self(self, r + 1);

                // Undo the steps for next iteration
                col.erase(c);
                pos_diag.erase(r + c);
                neg_diag.erase(r - c);
                board[r][c] = EMPTY;
            }
        };

        backtrack(backtrack, 0);
        return res;
    }
};