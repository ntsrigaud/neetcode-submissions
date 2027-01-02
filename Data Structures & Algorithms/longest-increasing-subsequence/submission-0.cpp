class Solution {
   public:
    int lengthOfLIS(vector<int>& nums) {
        const int N = static_cast<int>(nums.size());
        std::vector<int> LIS(N, 1);

        // DP -> Solve LIS for subproblems and cache them in revOrder
        for (int i = N - 1; i >= 0; --i) {
            // Walk back to build subseq at next idx
            // Ensure that it is increasing order
            for (int j = i + 1; j < N; ++j)
                if (nums[i] < nums[j])
                    LIS[i] = std::max(LIS[i], 1 + LIS[j]);  // `1 + LIS[j]`: new elt
        }

        return *(std::max_element(LIS.begin(), LIS.end()));
    }
};
