class Solution {
    // Standard 2-color cycle detection
    static constexpr uint8_t UNVISITED = 0;
    // static constexpr uint8_t VISITING = 1;
    static constexpr uint8_t VISITED = 1;

   public:
    bool validTree(int n, vector<vector<int>>& edges) {
        // Empty tree is valid tree
        if (n == 0) return true;

        // Create adjacency list
        std::vector<std::vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        // Track the state and count of visited nodes
        std::vector<uint8_t> state(n, UNVISITED);
        int n_visited = 0;

        auto hasCycle = [&](auto&& self, int node, int prev) -> bool {
            if (state[node] == VISITED) return true;

            state[node] = VISITED;

            // Recursively visit the neighbors
            for (int neighbor : adj[node]) {
                // Skip previous node
                if (neighbor == prev) continue;

                if (self(self, neighbor, node)) return true;
            }

            ++n_visited;

            return false;  // No cycle
        };

        return !hasCycle(hasCycle, 0, -1) && n_visited == n;
    }
};
