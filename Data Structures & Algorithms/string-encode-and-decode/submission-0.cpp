class Solution {
   public:
    string encode(vector<string>& strs) {
        string res{};
        for (auto& str : strs) {
            res += str;
            res += (char)128;
        }
        return res;
    }

    vector<string> decode(string s) {
        vector<string> res;
        string temp{};
        for (auto& c : s) {
            if (c == (char)128) {
                res.push_back(temp);
                temp.clear();
                continue;
            }
            temp.push_back(c);
        }
        return res;
    }
};
