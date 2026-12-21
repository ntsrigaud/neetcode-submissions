class Solution {
    using Edge = std::pair<int, int>;

public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        const size_t N = points.size();

        // Build adjacency list: [node, [cost, nei]]
        std::unordered_map<int, std::vector<Edge>> adj;
        adj.reserve(N);
        for (size_t i = 0; i < N; ++i) {
            const int x1 = points[i][0];
            const int y1 = points[i][1];

            for (size_t j = i + 1; j < N; ++j) {
                const int x2 = points[j][0];
                const int y2 = points[j][1];

                // Compute Manhattan distance
                const auto m_dist = std::abs(x2 - x1) + std::abs(y2 - y1);

                // Update the edge costs for the undirected edges
                adj[i].push_back({m_dist, j});
                adj[j].push_back({m_dist, i});
            }
        }

        // Prim's algorithm
        int min_cost = 0;
        int n_visited = 0;
        std::vector<bool> visited(N, false);

        std::priority_queue<Edge, std::vector<Edge>, std::greater<>> min_heap;
        min_heap.push({0, 0});

        while (n_visited < N) {
            auto [cost, cur_node] = min_heap.top();
            min_heap.pop();

            if (visited[cur_node])
                continue;

            min_cost += cost;
            visited[cur_node] = true;
            ++n_visited;

            // BFS core processing -> Visit neighbors
            for (const auto& [nei_cost, nei] : adj[cur_node]) {
                if (visited[nei])
                    continue;

                min_heap.push({nei_cost, nei});
            }
        }

        return min_cost;
    }
};
