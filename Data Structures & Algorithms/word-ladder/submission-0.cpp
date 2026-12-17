class Solution {
    static constexpr char WILDCARD = '*';

   public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        // Ensure that endword is part of the list
        if (std::ranges::find(wordList, endWord) == wordList.end()) return 0;

        const size_t N = wordList.size();

        // Seed the adjacency list of neighbors
        std::unordered_map<std::string, std::vector<std::string>> adj;
        adj.reserve(N * wordList.front().size());
        wordList.push_back(beginWord);  // Link begin work to graph

        for (const auto& word : wordList) {
            // Find all possible patterns for the word
            for (size_t i = 0; i < word.size(); ++i) {
                auto pattern = word;
                pattern[i] = WILDCARD;

                // Link current word to the cur pattern
                adj[pattern].push_back(word);
            }
        }

        // Track the state of each graph node
        std::unordered_set<std::string> visited;
        visited.insert(beginWord);

        // Init queue for BFS
        std::queue<std::string> q;
        q.push(beginWord);

        int min_word_seq = 1;  // beingWord -> 1

        while (!q.empty()) {
            // Process layer by layer
            for (size_t sz = q.size(); sz > 0; --sz) {
                auto word = q.front();
                q.pop();

                if (word == endWord) return min_word_seq;  // Word found

                // Add word's neighbors for next BFS iteration
                for (size_t j = 0; j < word.size(); ++j) {
                    auto pattern = word;
                    pattern[j] = WILDCARD;

                    // Get all the neighbors
                    for (const auto& n_word : adj[pattern]) {  // :)
                        if (visited.contains(n_word)) continue;

                        visited.insert(n_word);
                        q.push(n_word);
                    }
                }
            }

            ++min_word_seq;
        }

        return 0;  // Word not found
    }
};
