class Solution {
   public:
    int characterReplacement(string s, int k) {
        std::unordered_map<char, int> freq;
        int n = s.size();

        int l = 0;
        int r = 0;
        int maxFreq = 0;
        int maxLen = 0;
        while (r < n) {
            freq[s[r]]++;
            maxFreq = std::max(maxFreq, freq[s[r]]);
            while ((r - l + 1) - maxFreq > k) {
                // no need to check maxFreq char if our common char is dec here, 
                // if l is most common char no worries we had it maximize before
                // if any other char it will make the window valid again and wont change maxFreq
                freq[s[l]]--;
                l++;
            }
            maxLen = std::max(maxLen, r - l + 1);
            r++;
        }
        return maxLen;
    }
};
