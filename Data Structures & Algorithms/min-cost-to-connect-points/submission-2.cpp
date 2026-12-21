class Solution {
    static constexpr int X = 0;
    static constexpr int Y = 1;

public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        const size_t N = points.size();
        if (N <= 1)
            return 0; // Early stopping

        // Array-based Prim's algorithm
        // Holds cheapest known edge from MST to every unvisited node
        std::vector<int> min_dist(N, INT_MAX);
        std::vector<bool> visited(N, false);
        min_dist[0] = 0;

        int min_cost = 0;

        for (size_t step = 0; step < N; ++step) {
            // Pick unvisited node with smallest connection cost
            size_t u = N;
            int best = INT_MAX;

            for (size_t i = 0; i < N; ++i) {
                if (!visited[i] && min_dist[i] < best) {
                    best = min_dist[i];
                    u = i;
                }
            }

            // Mark as visited
            visited[u] = true;
            min_cost += best;

            // Relax distances to all remaining unvisited nodes on the fly
            const int x1 = points[u][X];
            const int y1 = points[u][Y];

            for (size_t v = 0; v < N; ++v) {
                if (!visited[v]) {
                    const int m_dist = std::abs(points[v][X] - x1) +
                                       std::abs(points[v][Y] - y1);
                    min_dist[v] = std::min(min_dist[v], m_dist);
                }
            }
        }

        return min_cost;
    }
};