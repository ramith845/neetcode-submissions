class Solution {
   public:
    int longestConsecutive(vector<int>& nums) {
        std::sort(nums.begin(), nums.end());

        size_t n = nums.size();
        size_t sequence_len{}, j{};
        int curr = nums[0];
        size_t i = 0;
        while (i < n) {
            if (curr != nums[i]) {
                curr = nums[i];
                j = 0;
            }
            while (i < n && nums[i] == curr) {
                i++;
            }
            j++;
            curr++;
            sequence_len = std::max(sequence_len, j);
        }

        return sequence_len;
    }
};
