class Solution {
    using Cell = std::pair<int, int>;

    static constexpr int DIRECTIONS[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

public:
    int swimInWater(vector<vector<int>>& grid) {
        const int N = static_cast<int>(grid.size());
        if (N <= 1)
            return 0;

        // Mark the visited positions
        std::vector<bool> visited(N * N, false);

        // Use Min Heap for next position: (time_taken, (r, c))
        std::priority_queue<std::pair<int, Cell>,
                            std::vector<std::pair<int, Cell>>, std::greater<>>
            min_heap;
        min_heap.push({grid[0][0], {0, 0}}); // Init with TL cell
        visited[0] = true;

        while (!min_heap.empty()) {
            const auto [time_taken, cell] = min_heap.top();
            const auto [r, c] = cell;
            min_heap.pop();

            // Check if we reached the destination
            if (r == N - 1 && c == N - 1)
                return time_taken;

            // Explore around for next move
            for (const auto& [dr, dc] : DIRECTIONS) {
                const int nr = r + dr;
                const int nc = c + dc;

                if (nr < 0 || nc < 0 || nr >= N || nc >= N ||
                    visited[nr * N + nc])
                    continue;

                // Mark the visited position
                visited[nr * N + nc] = true;
                const int new_time = std::max(grid[nr][nc], time_taken);
                min_heap.push({new_time, {nr, nc}});
            }
        }

        return -1; // Should not be reached
    }
};
