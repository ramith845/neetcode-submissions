#include <string>
class Solution {
   public:
    string encode(vector<string>& strs) {
        string res{};
        for (auto& str : strs) {
            res += (std::to_string(str.size()));
            res.push_back('#');
            res += str;
        }
        return res;
    }

    vector<string> decode(string s) {
        vector<string> res;
        size_t i = 0;
        while (i < s.size()) {
            size_t j = i;
            while (s[j] != '#') ++j;

            size_t sz = stoi(s.substr(i, j - i));
            i = j + 1;
            res.push_back(s.substr(i, sz));
            i += sz;
        }
        return res;
    }
};
