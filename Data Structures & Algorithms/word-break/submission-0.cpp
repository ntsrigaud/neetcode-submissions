class Solution {
   public:
    bool wordBreak(string s, vector<string>& wordDict) {
        const int N = s.size();

        std::vector<bool> dp(N + 1, false);
        dp[N] = true;  // Base case -> reached EOS

        // DP -> Solve substrings from EOS (reverse order)
        for (int i = N - 1; i >= 0; --i) {
            // Try to match every single word
            for (const std::string& word : wordDict) {
                const int M = static_cast<int>(word.size());

                if (i + M <= N && s.substr(i, M) == word)
                    dp[i] = dp[i + M];  // `i + M` -> Match the complete sentence
                // Early stopping -> One single way to break the sentence
                if (dp[i]) break;
            }
        }

        return dp[0];
    }
};
