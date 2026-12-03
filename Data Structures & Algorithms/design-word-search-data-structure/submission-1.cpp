class WordDictionary {
    // Only support alphabetical chars
    static constexpr size_t N_ALPHA = 26;
    static constexpr char WILDCARD = '.'; // Matches any char

    // TrieNode for prefix tree processing
    struct TrieNode {
        // Only 26 chars -> O(26) -> O(1) for looping
        std::array<std::unique_ptr<TrieNode>, N_ALPHA> children{};
        bool is_word = false;
    };

    // Dummy root node to process Tree structure
    std::unique_ptr<TrieNode> root = std::make_unique<TrieNode>();

    const size_t getCharIdx(const char ch) const {
        return static_cast<size_t>(ch - 'a');
    }

public:
    WordDictionary() = default; // root initialized by default

    void addWord(string word) {
        auto* cur = root.get();

        // Iteratively add each character
        for (char ch : word) {
            const size_t idx = getCharIdx(ch);

            // Ensure that each new char exists before moving to next
            if (!cur->children[idx])
                cur->children[idx] = std::make_unique<TrieNode>();

            cur = cur->children[idx].get();
        }

        // Mark end of word
        cur->is_word = true;
    }

    bool search(string word) {
        // Recursive DFS with backtracking helper specifically for wildcards
        auto dfs = [&](auto&& self, size_t w_idx, const TrieNode* cur) -> bool {
            if (!cur)
                return false;

            // Iterate over each possible tree branch
            for (size_t i = w_idx; i < word.size(); ++i) {
                if (word[i] == WILDCARD) {
                    // Recursive backtracking step
                    // Iteratively check each children for the rest of the words
                    for (const auto& child : cur->children)
                        if (self(self, i + 1, child.get()))
                            return true; // Found in a child node
                    return false;        // Not found at all
                }

                // Standard path -> no wildcard
                const size_t idx = getCharIdx(word[i]);
                if (!cur->children[idx])
                    return false;
                cur = cur->children[idx].get(); // Next char
            }

            return cur->is_word;
        };

        return dfs(dfs, 0, root.get());
    }
};