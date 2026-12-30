class Solution {
   public:
    int numDecodings(string s) {
        const int N = static_cast<int>(s.size());

        // Use recursive caching
        std::unordered_map<int, int> cache;
        cache.reserve(N);
        cache[N] = 1;  // Return 1 for empty strings

        auto dfs = [&](auto&& self, int i) -> int {
            auto it = cache.find(i);

            // Already cached or EOS
            if (it != cache.end()) return it->second;

            // Ensure that char code is valid
            if (s[i] == '0') return 0;

            // char code -> [1, 9]
            int res = self(self, i + 1);

            // char code -> double digit values up to 26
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
