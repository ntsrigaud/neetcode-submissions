class Solution {
    static constexpr int LAND = 1;
    static constexpr int WATER = 0;

   public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        if (grid.empty() || grid.front().empty()) return 0;

        const int ROWS = static_cast<int>(grid.size());
        const int COLS = static_cast<int>(grid.front().size());

        int max_area = 0;
        int cur_area = 0;

        // Recursive DFS flood fill to compute max area
        auto dfs = [&](auto&& self, int r, int c) -> void {
            if (r < 0 || c < 0 || r >= ROWS || c >= COLS || grid[r][c] == WATER) return;

            ++cur_area;
            grid[r][c] = WATER;
            self(self, r - 1, c);
            self(self, r + 1, c);
            self(self, r, c - 1);
            self(self, r, c + 1);
        };

        // Brute-force each cell to find islands and their areas
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                if (grid[r][c] == WATER) continue;

                cur_area = 0;  // Reset for each new island
                dfs(dfs, r, c);
                max_area = std::max(max_area, cur_area);
            }
        }

        return max_area;
    }
};
