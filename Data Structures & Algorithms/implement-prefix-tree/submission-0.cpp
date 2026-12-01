class PrefixTree {
    static constexpr size_t N_ALPHA = 26;
    struct TrieNode {
        std::array<std::unique_ptr<TrieNode>, N_ALPHA> children{};  // O(26) -> O(1)
        bool end_of_word = false;
    };

    std::unique_ptr<TrieNode> root = std::make_unique<TrieNode>();

    // Reusable helper to find last char of a word
    const TrieNode* findNode(const std::string_view word) const {
        const auto* cur = root.get();
        for (char ch : word) {
            // Check if children node exists first
            const size_t idx = static_cast<size_t>(ch - 'a');
            if (!cur->children[idx]) return nullptr;

            cur = cur->children[idx].get();
        }
        return cur;
    }

   public:
    PrefixTree() = default;

    void insert(string word) {
        auto* cur = root.get();

        for (char ch : word) {
            // Ensure each character is present first
            const size_t idx = static_cast<size_t>(ch - 'a');
            if (!cur->children[idx]) cur->children[idx] = std::make_unique<TrieNode>();

            // Move to next node
            cur = cur->children[idx].get();
        }

        // Mark the end of the word
        cur->end_of_word = true;
    }

    bool search(string word) const {
        const auto* last = findNode(word);

        // Only valid if last letter is marked
        return last && last->end_of_word;
    }

    bool startsWith(string prefix) const {
        const auto* last = findNode(prefix);
        return last;
    }
};
