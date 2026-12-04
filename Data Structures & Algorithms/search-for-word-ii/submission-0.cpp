class Solution {
    static constexpr size_t N_ALPHA = 26;
    static constexpr char VISITED = '.';

    struct TrieNode {
        std::array<std::unique_ptr<TrieNode>, N_ALPHA> children{};
        bool is_word = false;
    };

    // Dummy root node to use the prefix tree
    std::unique_ptr<TrieNode> root = std::make_unique<TrieNode>();

    const size_t getCharIdx(const char ch) const { return static_cast<size_t>(ch - 'a'); }
    void addWord(std::string_view word) {
        auto* cur = root.get();

        for (char ch : word) {
            const size_t idx = getCharIdx(ch);
            if (!cur->children[idx]) cur->children[idx] = std::make_unique<TrieNode>();
            cur = cur->children[idx].get();
        }

        cur->is_word = true;
    }

   public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        if (board.empty() || board.front().empty()) return {};

        const int ROWS = board.size();
        const int COLS = board.front().size();

        // Store all the words from list
        for (const auto& word : words) addWord(word);

        std::unordered_set<std::string> res;
        std::string cur_word;

        // Backtracking with recursive DFS algorithm
        auto dfs = [&](auto&& self, int r, int c, const TrieNode* cur) -> void {
            // Base cases -> OOB, chars not in Trie or cell is visited
            if (r < 0 || c < 0 || r >= ROWS || c >= COLS) return;

            const char ch = board[r][c];
            if (ch == VISITED) return;

            const size_t idx = getCharIdx(ch);
            if (!cur->children[idx]) return;

            board[r][c] = VISITED;           // Mark in-place
            cur = cur->children[idx].get();  // Move to next node
            cur_word += ch;                  // Compile word for next recursive step
            if (cur->is_word) res.insert(cur_word);

            // Recursively search for next character
            self(self, r - 1, c, cur);  // Up
            self(self, r + 1, c, cur);  // Down
            self(self, r, c - 1, cur);  // Left
            self(self, r, c + 1, cur);  // Right

            board[r][c] = ch;  // Backtrack
            cur_word.pop_back();
        };

        // Brute-force all cells -> Could be optimized
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c) dfs(dfs, r, c, root.get());

        std::vector<string> res_v;
        res_v.reserve(res.size());

        for (auto& word : res) res_v.push_back(word);

        return res_v;
    }
};
