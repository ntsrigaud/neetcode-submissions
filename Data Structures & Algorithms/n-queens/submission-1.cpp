class Solution {
    static constexpr char EMPTY = '.';
    static constexpr char QUEEN = 'Q';
    static constexpr int TAKEN = 1;
    static constexpr int FREE = 0;

public:
    vector<vector<string>> solveNQueens(int n) {
        // Use 3 sets to track occupied positions
        // Perf: use flat arrays to remove dynamic node allocs -> O(1) reads
        std::vector<uint8_t> col(n, 0);
        std::vector<uint8_t> pos_diag(2 * n - 1,
                                      0); // constant pos idx value -> r + c
        std::vector<uint8_t> neg_diag(
            2 * n - 1, 0); // constant neg idx value -> r - c + n - 1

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
                // Precompute for reuse
                const int d1 = r + c;
                const int d2 = r - c + n - 1;

                // Ensure position is not already taken
                if (col[c] || pos_diag[d1] || neg_diag[d2]) // Bit mask check
                    continue;

                // Update sets and mark position with new Queen
                col[c] = pos_diag[d1] = neg_diag[d2] = TAKEN;
                board[r][c] = QUEEN;

                // Recursive backtracking
                self(self, r + 1);

                // Undo the steps for next iteration
                col[c] = pos_diag[d1] = neg_diag[d2] = FREE;
                board[r][c] = EMPTY;
            }
        };

        backtrack(backtrack, 0);
        return res;
    }
};