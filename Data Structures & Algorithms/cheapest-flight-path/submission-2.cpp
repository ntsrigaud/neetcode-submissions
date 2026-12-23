class Solution {
    static constexpr int NA = -1;

public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst,
                          int k) {
        // Init path cost for all nodes to INFINITY
        std::vector<int> prices(n, INT_MAX);
        prices[src] = 0; // Except source node

        // Bellman-Ford Algorithm
        for (int i = 0; i < k + 1; ++i) {
            auto tmp_prices = prices;

            // Process all edges/flights
            for (const auto& flight : flights) {
                const int f_src = flight[0];
                const int f_dst = flight[1];
                const int f_price = flight[2];

                // Edge case -> Can't reach source node
                if (prices[f_src] == INT_MAX)
                    continue;

                // New shortest path ??
                tmp_prices[f_dst] =
                    std::min(prices[f_src] + f_price, tmp_prices[f_dst]);
            }

            // Promote tmp prices after propagation
            prices = std::move(tmp_prices);
        }

        return prices[dst] == INT_MAX ? NA : prices[dst];
    }
};
