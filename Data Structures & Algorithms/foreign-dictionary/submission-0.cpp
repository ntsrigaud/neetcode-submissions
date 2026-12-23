class Solution {
    static constexpr const char* INVALID = "";
    static constexpr size_t N_LETTERS = 26;

    // Standard 3-state detection cycle
    enum State : uint8_t { UNVISITED = 0, VISITING = 1, VISITED = 2 };

    using CharSet = std::unordered_set<char>;

   public:
    string foreignDictionary(vector<string>& words) {
        if (words.empty()) return INVALID;

        const size_t N = words.size();

        // Map every unique character of the words to a set
        // Ensure isolated nodes are not lost
        std::unordered_map<char, CharSet> adj;
        for (const auto& word : words)
            for (char ch : word) adj[ch];

        // Compare adj words to build directed edges
        for (size_t i = 0; i < N - 1; ++i) {
            const auto& w1 = words[i];
            const auto& w2 = words[i + 1];

            // Determine minimum length for checking prefixes order
            const auto min_len = std::min(w1.size(), w2.size());

            if (w1.size() > w2.size() && w1.substr(0, min_len) == w2.substr(0, min_len))
                return INVALID;

            // Process the characters between the pair of words
            // -> Find the first differing character
            for (size_t j = 0; j < min_len; ++j) {
                if (w1[j] != w2[j]) {
                    // Mark character order: w1[j] < w2[j]
                    adj[w1[j]].insert(w2[j]);
                    break;
                };
            }
        }

        std::vector<State> state(N_LETTERS, UNVISITED);
        std::string alpha_order;  // Result will be stored in reverse order
        alpha_order.reserve(adj.size());

        // PostOrder DFS to determine char order
        auto dfs = [&](auto&& self, char ch) -> bool {
            const size_t idx = static_cast<size_t>(ch - 'a');

            if (state[idx] == VISITING) return true;  // Cycle detected
            if (state[idx] == VISITED) return false;  // Already finished

            state[idx] = VISITING;

            // Recursively process the neighbors
            for (const auto& nei : adj[ch])
                if (self(self, nei)) return true;  // Cycle detected

            state[idx] = VISITED;
            alpha_order.push_back(ch);

            return false;
        };

        // Can start at any character -> Idempotent process
        for (const auto& [ch, _] : adj) {
            if (dfs(dfs, ch)) return INVALID;
        }

        // Fix original order before return
        std::ranges::reverse(alpha_order);
        return alpha_order;
    }
};
