class Solution {
   public:
    string longestPalindrome(string s) {
        const int N = static_cast<int>(s.size());
        std::string res;
        int res_len = 0;

        auto checkPalindrome = [&](int l, int r) -> void {
            while (l >= 0 && r < N && s[l] == s[r]) {
                // Update result if longer
                const int cur_len = r - l + 1;
                if (cur_len > res_len) {
                    res = s.substr(l, cur_len);
                    res_len = cur_len;
                }

                // Expand the pointers outward for next candidate
                --l;
                ++r;
            }
        };

        // Consider every position as the center and expand
        for (int i = 0; i < N; ++i) {
            // Checking odd length palindromes
            checkPalindrome(i, i);

            // Checking even length ones
            checkPalindrome(i, i + 1);
        }

        return res;
    }
};
