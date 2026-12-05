class Solution {
    static constexpr size_t N_ALPHA = 26;
    static constexpr char VISITED = '.';

    struct TrieNode {
        std::array<std::unique_ptr<TrieNode>, N_ALPHA> children{};
        const std::string* word =
            nullptr;              // Non-null marks end of an unfound word
        uint16_t child_count = 0; // # of active non-null children
    };

    // Dummy root node to use the prefix tree
    std::unique_ptr<TrieNode> root = std::make_unique<TrieNode>();

    size_t getCharIdx(const char ch) const {
        return static_cast<size_t>(ch - 'a');
    }

    void addWord(const std::string& word) {
        TrieNode* cur = root.get();

        for (char ch : word) {
            const size_t idx = getCharIdx(ch);
            if (!cur->children[idx]) {
                cur->children[idx] = std::make_unique<TrieNode>();
                ++cur->child_count;
            }
            cur = cur->children[idx].get();
        }

        // Store words for easy retrieval later w/o hash set -> O(1)
        cur->word = &word;
    }

public:
    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {
        if (board.empty() || board.front().empty())
            return {};

        const int ROWS = static_cast<int>(board.size());
        const int COLS = static_cast<int>(board.front().size());

        // Store all the words from list
        for (const auto& word : words)
            addWord(word);

        std::vector<std::string> res;
        res.reserve(words.size());

        // Backtracking with recursive DFS algorithm
        auto dfs = [&](auto&& self, int r, int c, TrieNode* parent) -> void {
            // Base cases -> OOB, chars not in Trie or cell is visited
            if (r < 0 || c < 0 || r >= ROWS || c >= COLS)
                return;

            const char ch = board[r][c];
            if (ch == VISITED)
                return;

            const size_t idx = getCharIdx(ch);
            TrieNode* cur = parent->children[idx].get();
            if (!cur)
                return;

            // Record match and clear marker to prevent duplicates
            if (cur->word) {
                res.push_back(*cur->word);
                cur->word = nullptr;
            }

            // Search neighbors only if node still leads to unfound words
            if (cur->child_count > 0) {
                board[r][c] = VISITED; // Mark in-place

                self(self, r - 1, c, cur); // Up
                self(self, r + 1, c, cur); // Down
                self(self, r, c - 1, cur); // Left
                self(self, r, c + 1, cur); // Right

                board[r][c] = ch; // Backtrack
            }

            // Prune dead leaf node to avoid redundant future searches
            if (cur->child_count == 0 && !cur->word) {
                parent->children[idx].reset();
                --parent->child_count;
            }
        };

        // Brute-force all cells -> Could be optimized
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                if (root->child_count == 0)
                    return res; // Early exit once all words are found w/o dups
                dfs(dfs, r, c, root.get());
            }
        }
        return res;
    }
};
