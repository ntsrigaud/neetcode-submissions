class Solution {
   public:
    int minCostClimbingStairs(vector<int>& cost) {
        if (cost.size() < 2) return -1;

        // Append a placeholder to the array for the last jump
        cost.push_back(0);
        const int N = static_cast<int>(cost.size());

        // DP -> Process the array in reverse order for the optimal cost
        // Start at N - 3 to have the last jump position in bound
        for (int step = N - 3; step >= 0; --step) {
            cost[step] += std::min(cost[step + 1], cost[step + 2]);
        }

        // Min cost stored at either first or second stairstep
        return std::min(cost[0], cost[1]);
    }
};
