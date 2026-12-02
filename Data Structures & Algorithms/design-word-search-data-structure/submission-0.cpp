class WordDictionary {
    static constexpr size_t N_ALPHA = 26;
    static constexpr char WILDCARD = '.';

    struct TrieNode {
        std::array<std::unique_ptr<TrieNode>, N_ALPHA> children{};
        bool end_of_word = false;
    };

    std::unique_ptr<TrieNode> root = std::make_unique<TrieNode>();

    bool dfsSearch(std::string_view word, size_t pos, const TrieNode* cur) const {
        for (size_t i = pos; i < word.size(); ++i) {
            const char ch = word[i];

            if (ch == WILDCARD) {
                for (const auto& child : cur->children) {
                    if (child && dfsSearch(word, i + 1, child.get())) {
                        return true;
                    }
                }
                return false;
            }

            const size_t idx = static_cast<size_t>(ch - 'a');
            if (!cur->children[idx]) return false;
            cur = cur->children[idx].get();
        }

        return cur->end_of_word;
    }

public:
    WordDictionary() = default;

    void addWord(std::string_view word) {
        auto* cur = root.get();
        for (char ch : word) {
            const size_t idx = static_cast<size_t>(ch - 'a');
            if (!cur->children[idx]) {
                cur->children[idx] = std::make_unique<TrieNode>();
            }
            cur = cur->children[idx].get();
        }
        cur->end_of_word = true;
    }

    bool search(std::string_view word) const {
        return dfsSearch(word, 0, root.get());
    }
};