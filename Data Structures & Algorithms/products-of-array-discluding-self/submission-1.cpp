class Solution {
   public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        int prod{1};
        int zeroCnt{0};
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                zeroCnt++;
                continue;
            }
            prod *= nums[i];
        }
        if (zeroCnt > 1) return vector<int>(n);
        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            if (zeroCnt == 1 && nums[i] == 0) {
                res[i] = prod;
                continue;
            }
            if (zeroCnt == 0) res[i] = prod / nums[i];
        }
        return res;
    }
};
