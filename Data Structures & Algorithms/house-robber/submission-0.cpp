class Solution {
   public:
    int rob(vector<int>& nums) {
        // Maintain the last two houses that can be robbed
        int loot1 = 0;
        int loot2 = 0;

        // DP -> break down each robberies into subproblems
        // that can be resolved using previously computed solutions
        for (int house : nums) {
            // Compute maximum that is possible to rob up to cur house
            // [loot1, loot2, house, nxt_house, ...]
            // No robbing from adjacent houses
            auto tmp = std::max(house + loot1, loot2);
            loot1 = loot2;
            loot2 = tmp;
        }

        return loot2;  // Last value from entire neighborhood
    }
};
