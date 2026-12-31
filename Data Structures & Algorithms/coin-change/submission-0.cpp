class Solution {
    static constexpr int IMPOSSIBLE = -1;

   public:
    int coinChange(vector<int>& coins, int amount) {
        // DP Bottom-up with memoization table [0,...,amnt]
        const int N = amount + 1;
        std::vector<int> dp(N, N);
        dp[0] = 0;  // Base case

        // Bottom-up -> solve sub-problems (smaller amnt) first
        for (int a = 1; a <= amount; ++a) {
            // Check every coins for possible solutions
            for (int c : coins) {
                // Apply reccurence relation if valid
                if (a - c >= 0) {
                    dp[a] = std::min(dp[a], 1 + dp[a - c]);  // 1 -> current coin
                }
            }
        }

        // Ensure we have a valid result
        return (dp[amount] != N) ? dp[amount] : IMPOSSIBLE;
    }
};
