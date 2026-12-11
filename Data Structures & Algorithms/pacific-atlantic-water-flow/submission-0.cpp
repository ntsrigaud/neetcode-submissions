class Solution {
    struct Coord {
        int r = 0;
        int c = 0;

        bool operator==(const Coord&) const = default;
    };

    struct CoordHash {
        size_t operator()(const Coord& coord) const noexcept {
            // Pack two 32-bit ints into a single 64-bit integer for
            // collision-free hashing
            const uint64_t packed =
                (static_cast<uint64_t>(static_cast<uint32_t>(coord.r)) << 32) |
                static_cast<uint32_t>(coord.c);
            return std::hash<uint64_t>{}(packed);
        }
    };

    using CoordSet = std::unordered_set<Coord, CoordHash>;

    static constexpr int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        if (heights.empty() || heights.front().empty())
            return {};

        const int ROWS = static_cast<int>(heights.size());
        const int COLS = static_cast<int>(heights.front().size());

        CoordSet pacific;
        CoordSet atlantic;

        auto isOOB = [&](int r, int c) -> bool {
            return r < 0 || c < 0 || r >= ROWS || c >= COLS;
        };

        auto dfs = [&](auto&& self, int r, int c, CoordSet& visit,
                       int prev_height) -> void {
            // Check if position has already been visited, OOB or can't proceed
            // further
            if (isOOB(r, c) || visit.contains({r, c}) ||
                heights[r][c] < prev_height)
                return;

            // Check if we can still proceed further
            // const int cur_height = heights[r][c];
            // if (cur_height < prev_height)

            // Visit the new cell
            visit.insert({r, c});

            // Perform DFS on each of its 4-dirs neighbors
            for (const auto& [dr, dc] : DIRS) {
                const int nr = r + dr;
                const int nc = c + dc;

                if (isOOB(nr, nc))
                    continue;

                self(self, nr, nc, visit, heights[r][c]);
            }
        };

        // Going from the ocean to the cells -> <-
        for (int c = 0; c < COLS; ++c) {
            // Visit each cells in top row that can reach pacific ocean
            dfs(dfs, 0, c, pacific,
                heights[0][c]); // Allowed to visit constant height

            // Visit each cells in the last row reaching atlantic ocean
            dfs(dfs, ROWS - 1, c, atlantic, heights[ROWS - 1][c]);
        }

        for (int r = 0; r < ROWS; ++r) {
            // DFS on every position from leftmost column
            dfs(dfs, r, 0, pacific, heights[r][0]);

            // Now from the last column
            dfs(dfs, r, COLS - 1, atlantic, heights[r][COLS - 1]);
        }

        // Brute-force every position in the grid to get resulting cells
        std::vector<std::vector<int>> res;
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c)
                if (pacific.contains({r, c}) && atlantic.contains({r, c}))
                    res.push_back({r, c});

        return res;
    }
};
