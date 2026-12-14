class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        int minVal = prices[0];
        int maxProfit = 0;
        for (size_t i = 1; i < prices.size(); i++) {
            maxProfit = std::max(maxProfit, prices[i] - minVal);
            minVal = std::min(minVal, prices[i]);
        }
        return maxProfit;
    }
};
