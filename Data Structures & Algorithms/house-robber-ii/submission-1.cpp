class Solution {
   public:
    int rob(vector<int>& nums) {
        const size_t N = nums.size();

        // Early return
        if (N == 0) return 0;
        if (N == 1) return nums[0];

        auto rob_util = [&](size_t start, size_t end) -> int {
            int loot1 = 0;
            int loot2 = 0;

            for (size_t i = start; i <= end; ++i) {
                auto new_loot = std::max(loot1 + nums[i], loot2);
                loot1 = loot2;
                loot2 = new_loot;
            }

            return loot2;
        };

        // First and last houses are adjacent in a circle: skip one of them
        return std::max(rob_util(1, N - 1), rob_util(0, N - 2));
    }
};
