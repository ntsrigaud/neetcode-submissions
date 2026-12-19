class Solution {
    static constexpr int IMPOSSIBLE = -1;

    struct Dest {
        int weight = 0;
        int dest = 0;

        bool operator>(const Dest& other) const noexcept { return weight > other.weight; }
    };

   public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // Create adj list for the graph edges
        std::unordered_map<int, std::vector<Dest>> edges;
        edges.reserve(n);

        // Retrieve list of neighbors of each nodes
        for (const auto& edge : times) edges[edge[0]].push_back({edge[1], edge[2]});

        // Use a MinHeap for Dijkstra's BFS Shortest Path
        std::priority_queue<Dest, std::vector<Dest>, std::greater<Dest>> min_heap;
        min_heap.push({0, k});  // Push starting node -> WEIGHT FIRST

        // Keep track of all visited nodes
        std::unordered_set<int> visited;
        visited.reserve(n);

        int delay_time = 0;

        // BFS -> Shortest Path with layer by layer processing
        while (!min_heap.empty()) {
            const auto [cur_weight, cur_node] = min_heap.top();
            min_heap.pop();

            // Skip visited node
            if (visited.contains(cur_node)) continue;

            visited.insert(cur_node);
            delay_time = std::max(delay_time, cur_weight);

            // Core BFS algorithm -> Unvisited neighbors processing
            for (const auto& [nei, nei_weight] : edges[cur_node]) {
                if (visited.contains(nei)) continue;

                min_heap.push({nei_weight + cur_weight, nei});  // Total path
            }
        }

        return (static_cast<int>(visited.size()) == n) ? delay_time : IMPOSSIBLE;
    }
};
