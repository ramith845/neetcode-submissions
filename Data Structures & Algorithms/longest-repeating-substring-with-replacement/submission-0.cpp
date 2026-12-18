class Solution {
   public:
    int characterReplacement(string s, int k) {
        std::unordered_map<char, int> freq;
        int n = s.size();

        int l = 0;
        int r = 0;
        int maxFreq = 0;
        int maxLen = 0;
        while (l < n && r < n) {
            freq[s[r]]++;
            maxFreq = std::max(maxFreq, freq[s[r]]);
            if ((r - l + 1) - maxFreq > k) {
                maxFreq = std::max(maxFreq, freq[s[l]] - 1);
                freq[s[l]]--;
                l++;
            }
            maxLen = std::max(maxLen, r - l + 1);
            r++;
        }
        return maxLen;
    }
};
