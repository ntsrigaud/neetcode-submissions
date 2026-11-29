class Solution {
    static constexpr std::array<std::string_view, 10> KEYPAD = {
        "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

   public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        // Compute resulting vector size
        size_t total = 1;
        for (char d : digits) total *= KEYPAD[d - '0'].size();

        std::vector<std::string> res;
        res.reserve(total);

        // Backtracking with recursive DFS
        std::string current;
        current.reserve(digits.size());

        auto dfs = [&](auto&& self, size_t i) -> void {
            // Base case -> Current string reach max size
            if (current.size() == digits.size()) {
                res.push_back(current);
                return;
            }

            // Recursively retrieve all combinations
            for (char ch : KEYPAD[digits[i] - '0']) {
                current.push_back(ch);
                self(self, i + 1);
                current.pop_back();
            }
        };

        dfs(dfs, 0);
        return res;
    }
};