class Solution {
   public:
    int climbStairs(int n) {
        // Reverse Fibbonaci series
        int first = 1;
        int second = 1;

        // DP with two variables
        for (int i = 0; i < n - 1; ++i) {
            int tmp = first;
            first += second;
            second = tmp;
        }

        return first;
    }
};
