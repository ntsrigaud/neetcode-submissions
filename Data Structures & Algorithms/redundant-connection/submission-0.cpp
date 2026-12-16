class Solution {
   public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        const int N = static_cast<int>(edges.size());

        // Track the list of parent of nodes -> Union Find Algorithm
        // Also maintain the rank of each connected component
        std::vector<int> parent(N + 1, 0);
        std::vector<int> rank(N + 1, 1);
        for (int node = 1; node < N + 1; ++node) parent[node] = node;

        auto find = [&](auto&& self, int n) -> int {
            if (n == parent[n]) return n;

            // Recursively get the parent -> PATH COMPRESSION
            parent[n] = self(self, parent[n]);

            return parent[n];
        };

        auto unionHelper = [&](auto&& self, int n1, int n2) -> bool {
            // Skip union if same parents
            const auto p1 = find(find, n1);
            const auto p2 = find(find, n2);
            if (p1 == p2) return false;

            // Union by rank
            if (rank[p1] > rank[p2]) {
                parent[p2] = p1;
                rank[p1] += rank[p2];  // Increased by new child's rank
            } else {
                parent[p1] = p2;
                rank[p2] += rank[p1];
            }

            return true;
        };

        // Brute-force connecting each pair of nodes
        for (const auto& edge : edges) {
            if (!unionHelper(unionHelper, edge[0], edge[1])) return edge;
        }

        return {};
    }
};
