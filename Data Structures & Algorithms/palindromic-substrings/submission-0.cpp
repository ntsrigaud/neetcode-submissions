class Solution {
   public:
    int countSubstrings(string s) {
        const int N = static_cast<int>(s.size());
        int count = 0;

        auto countPalindromes = [&](int l, int r) -> bool {
            while (l >= 0 && r < N && s[l] == s[r]) {
                // Every valid expansion is a distinct palindrome
                ++count;
                --l;
                ++r;
            }

            return r - l > 0;
        };

        // Check each position as the center
        for (int i = 0; i < N; ++i) {
            countPalindromes(i, i);
            countPalindromes(i, i + 1);
        }

        return count;
    }
};
