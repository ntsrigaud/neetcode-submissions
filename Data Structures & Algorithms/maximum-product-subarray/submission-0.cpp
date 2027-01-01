class Solution {
   public:
    int maxProduct(vector<int>& nums) {
        int res = *(std::max_element(nums.begin(), nums.end()));

        // DP -> Track current min and max for continuous max product
        int cur_min = 1;
        int cur_max = 1;

        for (int n : nums) {
            int tmp = cur_max * n;  // Store before updating max

            // Include `n` to handle automatic reset for `0`
            // `n` starts a fresh subarray on its own
            cur_max = std::max({n, n * cur_min, tmp});
            cur_min = std::min({n, n * cur_min, tmp});
            
            res = std::max({res, cur_max});
        }

        return res;
    }
};
