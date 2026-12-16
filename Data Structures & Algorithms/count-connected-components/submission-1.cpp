class Solution {
    static constexpr uint8_t UNVISITED = 0;
    static constexpr uint8_t VISITED = 1;

   public:
    int countComponents(int n, vector<vector<int>>& edges) {
        // Create adjacency list
        std::vector<std::vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        // Track the state of visited nodes & result
        std::vector<uint8_t> state(n, UNVISITED);
        int n_components = 0;

        auto dfs = [&](auto&& self, int node) -> void {
            state[node] = VISITED;

            // Recursively visit the neighbors
            for (int neighbor : adj[node]) {
                if (state[neighbor] == UNVISITED) {
                    self(self, neighbor);
                };
            }
        };

        // Traverse each component and mark the visited nodes
        for (int node = 0; node < n; ++node) {
            // Skip visited nodes & components
            if (state[node] == VISITED) continue;

            dfs(dfs, node);
            ++n_components;
        }

        return n_components;
    }
};
