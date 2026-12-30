class Solution {
    static constexpr int UNVISITED = -1;

   public:
    int numDecodings(string s) {
        const int N = static_cast<int>(s.size());

        // Use recursive caching with a flat memo table
        std::vector<int> cache(N + 1, UNVISITED);
        cache[N] = 1;

        auto dfs = [&](auto&& self, int i) -> int {
            // Already cached or EOS
            if (cache[i] != UNVISITED) return cache[i];

            // Ensure that char code is valid
            if (s[i] == '0') return 0;

            // Single digit -> [1, 9]
            int res = self(self, i + 1);

            // Double digit -> [10, 26]
            if (i + 1 < N && (s[i] == '1' || s[i] == '2' && (s[i + 1] == '0' || s[i + 1] == '1' ||
                                                             s[i + 1] == '2' || s[i + 1] == '3' ||
                                                             s[i + 1] == '4' || s[i + 1] == '5' ||
                                                             s[i + 1] == '6')))
                res += self(self, i + 2);

            cache[i] = res;
            return res;
        };

        return dfs(dfs, 0);
    }
};
