class Solution {
   public:
    int lengthOfLongestSubstring(string s) {
        size_t left = 0;
        size_t right = 0;
        size_t maxLength = 0;
        size_t n = s.size();
        std::array<size_t, 128> set{};

        while (right < n) {
            if (set[s[right]]) {
                left = std::max(set[s[right]] /* 1 based index so +1 not needed*/, left);
            }
            set[s[right]] = right + 1;  // 1 based indexing used
            right++;
            maxLength = std::max(right - left, maxLength);
        }

        return maxLength;
    }
};
