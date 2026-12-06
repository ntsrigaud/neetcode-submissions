class Solution {
    static constexpr char LAND = '1';
    static constexpr char WATER = '0';

public:
    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty() || grid.front().empty())
            return 0;

        const int ROWS = static_cast<int>(grid.size());
        const int COLS = static_cast<int>(grid.front().size());

        int n_islands = 0;

        // Recursive DFS flood fill to sink an entire connected island
        auto dfs = [&](auto&& self, int r, int c) -> void {
            if (r < 0 || c < 0 || r >= ROWS || c >= COLS || grid[r][c] == WATER)
                return;

            // In-place marking of all adjacent LAND cells
            grid[r][c] = WATER;
            self(self, r - 1, c);
            self(self, r + 1, c);
            self(self, r, c - 1);
            self(self, r, c + 1);
        };

        // Brute-force each cell positions for separated islands
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                if (grid[r][c] == WATER)
                    continue;

                // New island discovered
                ++n_islands;
                dfs(dfs, r, c); // Mark in-place
            }
        }

        return n_islands;
    }
};
