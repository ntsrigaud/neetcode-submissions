class Solution {
    static constexpr char FREE = 'O';
    static constexpr char MARKED = 'T';
    static constexpr char CAPTURED = 'X';

    static constexpr int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

   public:
    void solve(vector<vector<char>>& board) {
        if (board.empty() || board.front().empty()) return;

        const int ROWS = static_cast<int>(board.size());
        const int COLS = static_cast<int>(board.front().size());

        auto isOOB = [&](int r, int c) -> bool { return r < 0 || c < 0 || r >= ROWS || c >= COLS; };

        auto isBorderRegion = [&](int r, int c) -> bool {
            return r == 0 || c == 0 || r == ROWS - 1 || c == COLS - 1;
        };

        auto dfsMark = [&](auto&& self, int r, int c) -> void {
            if (isOOB(r, c) || board[r][c] != FREE) return;

            board[r][c] = MARKED;

            for (const auto& [dr, dc] : DIRS) {
                const int nr = r + dr;
                const int nc = c + dc;
                self(self, nr, nc);
            }
        };

        // 1. Mark unsurrounded regions: O -> T
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c)
                if (board[r][c] == FREE && isBorderRegion(r, c)) dfsMark(dfsMark, r, c);

        // 2. Capture surrounded regions: O -> X
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c)
                if (board[r][c] == FREE) board[r][c] = CAPTURED;

        // 3. Restore unsurrounded regions: T -> O
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c)
                if (board[r][c] == MARKED) board[r][c] = FREE;
    }
};
