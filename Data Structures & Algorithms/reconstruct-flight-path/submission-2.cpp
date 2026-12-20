class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        // Hierholzer's Algorithm -> O(E*log(E))
        const size_t N = tickets.size();

        // Build adj list -> 2nd component in lexical order
        std::unordered_map<std::string, std::vector<std::string>> adj;
        adj.reserve(N);
        for (const auto& path : tickets) {
            // Assuming always pair of elements
            const auto src = path.front();
            const auto dst = path.back();

            adj[src].push_back(dst);
        }

        // Sort in reverse order lexicolographically
        // Smallest airport is at the back
        for (auto& [src, dests] : adj)
            std::ranges::sort(dests, std::greater<>{});

        std::vector<std::string> path;
        path.reserve(N + 1);

        // Find valid path using DFS with backtracking
        auto findPath = [&](auto&& self, const std::string& src) -> void {
            auto it = adj.find(src);

            // Ensure we have outgoing edges
            if (it != adj.end()) {
                auto& dests = it->second;

                // Recursively process neighbors
                while (!dests.empty()) {
                    std::string nei = std::move(dests.back());
                    dests.pop_back();
                    self(self, nei);
                }
            }

            // Post-order push to handle dead ends
            path.push_back(src);
        };

        findPath(findPath, "JFK");
        std::ranges::reverse(path);

        return path;
    }
};
