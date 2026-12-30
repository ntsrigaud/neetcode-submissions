class Solution {
   public:
    int numDecodings(string s) {
        const int N = static_cast<int>(s.size());

        // Use recursive caching with a flat memo table
        std::vector<int> cache(N + 1, 0);
        cache[N] = 1;

        // DP algorithm -> Bottom-up solution
        for (int i = N - 1; i >= 0; --i) {
            // '0' cannot be decoded by itself
            if (s[i] == '0') continue;

            // Single digit -> [1, 9]
            cache[i] = cache[i + 1];

            // Double digit -> [10, 26]
            if (i + 1 < N && (s[i] == '1' || s[i] == '2' && s[i + 1] <= '6'))
                cache[i] += cache[i + 2];
        };

        return cache[0];
    }
};
