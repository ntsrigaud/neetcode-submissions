class Solution {
    static constexpr int EMPTY = 0;
    static constexpr int FRESH = 1;
    static constexpr int ROTTEN = 2;

    static constexpr int IMPOSSIBLE = -1;
    static constexpr int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    struct Coord {
        int r = 0;
        int c = 0;
    };

   public:
    int orangesRotting(vector<vector<int>>& grid) {
        if (grid.empty() || grid.front().empty()) return EMPTY;

        const int ROWS = static_cast<int>(grid.size());
        const int COLS = static_cast<int>(grid.front().size());

        int time = 0;
        int fresh = 0;
        std::queue<Coord> q;

        // Count fresh fruits and track rotten ones
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                const int cell = grid[r][c];
                if (cell == FRESH)
                    ++fresh;
                else if (cell == ROTTEN)
                    q.push({r, c});
            }
        }

        // Multi-source BFS
        while (!q.empty() && fresh > 0) {
            // Pop all rotten fruits and mark adjacent fresh ones as rotten
            for (size_t i = q.size(); i > 0; --i) {
                const auto [r, c] = q.front();
                q.pop();

                for (const auto& [dr, dc] : DIRS) {
                    const int nr = r + dr;
                    const int nc = c + dc;

                    if (nr < 0 || nc < 0 || nr >= ROWS || nc >= COLS || grid[nr][nc] != FRESH)
                        continue;
                    grid[nr][nc] = ROTTEN;
                    q.push({nr, nc});
                    --fresh;
                }
            }

            ++time;
        }

        // Ensure that no fresh fruit is left to return time
        return fresh == 0 ? time : IMPOSSIBLE;
    }
};
