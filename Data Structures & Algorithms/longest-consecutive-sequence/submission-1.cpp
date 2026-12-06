class Solution {
   public:
    int longestConsecutive(vector<int>& nums) {
        std::unordered_set<int> set;
        for (auto num : nums) {
            set.insert(num);
        }

        size_t sequence_len{};
        size_t n = nums.size();
        size_t i = 0, j = 0;
        while (i < n) {
            if (!set.count(nums[i] - 1)) {
                while (j < n && set.count(nums[i] + j)) {
                    sequence_len = std::max(sequence_len, j + 1);
                    j++;
                }
                j = 0;
            }
            i++;
        }

        return sequence_len;
    }
};
