class Solution {
   public:
    bool isPalindrome(string s) {
        size_t l = 0;
        size_t r = s.size() - 1;

        while (l <= r) {
            if (l < r && !std::isalnum(s[l])) {
                l++;
                continue;
            }

            if (l < r && !std::isalnum(s[r])) {
                r--;
                continue;
            }

            if (std::tolower(s[l]) != std::tolower(s[r])) {
                return false;
            }
            r--;
            l++;
        }
        return true;
    }
};
