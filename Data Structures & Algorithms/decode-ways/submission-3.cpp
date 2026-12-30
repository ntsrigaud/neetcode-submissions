class Solution {
public:
    int numDecodings(string s) {
        const int N = static_cast<int>(s.size());

        // Use recursive caching with two rolling variables
        int cache1 = 1; // Return 1 for empty strings
        int cache2 = 0;

        // DP algorithm -> Bottom-up solution
        for (int i = N - 1; i >= 0; --i) {
            int tmp = 0;

            // '0' cannot be decoded by itself
            if (s[i] != '0') {
                // Single digit -> [1, 9]
                tmp = cache1;

                // Double digit -> [10, 26]
                if (i + 1 < N &&
                    (s[i] == '1' || s[i] == '2' && s[i + 1] <= '6'))
                    tmp += cache2;
            }

            // Roll window left
            cache2 = cache1;
            cache1 = tmp;
        };

        return cache1;
    }
};
