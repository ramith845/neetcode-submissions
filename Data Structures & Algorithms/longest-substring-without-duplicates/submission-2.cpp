class Solution {
   public:
    int lengthOfLongestSubstring(string s) {
        size_t left = 0;
        size_t right = 0;
        size_t maxLength = 0;
        size_t n = s.size();
        std::array<bool, 128> set{};
        
        while (right < n) {
            
            while (set[s[right]]) {
                set[s[left++]] = false;
            }
            
            set[s[right++]] = true;
            maxLength = std::max(right - left, maxLength);
        }

        return maxLength;
    }
};
