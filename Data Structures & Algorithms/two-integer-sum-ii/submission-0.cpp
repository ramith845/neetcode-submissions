class Solution {
   public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int l = 0;
        int r = numbers.size() - 1;
        while (l < r) {
            int curr = numbers[l] + numbers[r];
            if (curr == target) return {l + 1, r + 1};
            if (curr < target) {
                l++;
                continue;
            }

            if (curr > target) {
                r--;
                continue;
            }
        }

        return {l + 1, r + 1};
    }
};
