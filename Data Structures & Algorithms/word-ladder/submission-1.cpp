class Solution {
    static constexpr char WILDCARD = '*';

public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        // Ensure that endword is part of the list
        if (std::ranges::find(wordList, endWord) == wordList.end())
            return 0;

        const size_t N = wordList.size();
        const size_t L = beginWord.size(); // L wildcard patterns for each word

        // Seed the adjacency list of neighbors
        std::unordered_map<std::string, std::vector<std::string>> adj;
        adj.reserve((N + 1) * L);

        // Find all possible patterns for the word
        auto addWord = [&](const std::string& word) -> void {
            std::string pattern = word; // Easy to reuse for creating patterns
            for (size_t i = 0; i < L; ++i) {
                const char orig = pattern[i];
                pattern[i] = WILDCARD;
                adj[pattern].push_back(word);
                pattern[i] = orig; // In-place rest
            }
        };

        for (const auto& word : wordList)
            addWord(word);

        // Track the state of each graph node
        std::unordered_set<std::string> visited;
        visited.reserve(N + 1);
        visited.insert(beginWord);

        // Init queue for BFS
        std::queue<std::string> q;
        q.push(beginWord);

        int min_word_seq = 1; // beingWord -> 1

        while (!q.empty()) {
            // Process layer by layer
            for (size_t sz = q.size(); sz > 0; --sz) {
                std::string word = std::move(q.front());
                q.pop();

                if (word == endWord)
                    return min_word_seq; // Word found

                // Add word's neighbors for next BFS iteration
                std::string pattern = word;
                for (size_t j = 0; j < L; ++j) {
                    const char orig = pattern[j];
                    pattern[j] = WILDCARD;

                    // Get all the neighbors
                    auto it = adj.find(pattern);
                    if (it != adj.end()) {
                        for (const auto& n_word : it->second) { // :)
                            if (visited.insert(n_word).second)
                                q.push(n_word);
                        }

                        // Clear bucket to avoid re-scanning cur pattern
                        it->second.clear();
                    }

                    pattern[j] = orig; // In-place restoration
                }
            }

            ++min_word_seq;
        }

        return 0; // Word not found
    }
};
