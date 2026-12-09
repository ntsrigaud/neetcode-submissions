class Solution {
    static constexpr int WATER = -1;
    static constexpr int TREASURE = 0;
    static constexpr int LAND = 2147483647;

    // Map each moving directions offsets
    static constexpr int DIRECTIONS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

   public:
    void islandsAndTreasure(vector<vector<int>>& grid) {
        if (grid.empty() || grid.front().empty()) return;

        // Retrieve grid dimensions
        const int ROWS = static_cast<int>(grid.size());
        const int COLS = static_cast<int>(grid.front().size());

        // Use queue for Multi-source BFS
        std::queue<std::pair<int, int>> q;

        // Init queue with all treasure cells
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c)
                if (grid[r][c] == TREASURE) q.emplace(r, c);

        // Iterative Multi-Source BFS -> O(R*C)
        while (!q.empty()) {
            // Pop next closest cell in FIFO wavefront order
            const auto [r, c] = q.front();
            q.pop();

            const int next_dist = grid[r][c] + 1;

            for (const auto& [dr, dc] : DIRECTIONS) {
                // Get neighbor coordinates
                const int nr = r + dr;
                const int nc = c + dc;

                // Update only unvisited LAND
                // First visit is always the shortest
                if (nr < 0 || nc < 0 || nr >= ROWS || nc >= COLS || grid[nr][nc] != LAND) continue;

                // Record shortest distance and enqueue for next frontier
                grid[nr][nc] = next_dist;
                q.emplace(nr, nc);
            }
        }
    }
};
