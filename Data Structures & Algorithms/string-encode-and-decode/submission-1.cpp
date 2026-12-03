#include <string>
class Solution {
   public:
    string encode(vector<string>& strs) {
        string res{};
        for (auto& str : strs) {
            res += (std::to_string(str.size()));
            res.push_back(',');
        }
        res.push_back('#');
        for (auto& str : strs) {
            res += str;
        }
        return res;
    }

    vector<string> decode(string s) {
        vector<string> res;
        vector<size_t> sizes{};

        size_t i{};
        while (s[i] != '#') {
            size_t j = i;
            while (s[j] != ',') {
                ++j;
            }
            size_t num = stoi(s.substr(i, i-j));
            sizes.push_back(num);
            i = j + 1;
        }
        ++i;
        for (auto num : sizes) {
            res.push_back(s.substr(i, num));
            i += num;
        }
        return res;
    }
};
