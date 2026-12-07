class Solution {
   public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        for (auto it = numbers.begin(); it != numbers.end(); ++it) {
            auto l = it + 1;
            auto r = numbers.end();

            int i = target - *it;
            auto itx = std::lower_bound(l, r, i);
            if (itx != numbers.end() && *itx == i) {
                return {static_cast<int>(it - numbers.begin() + 1),
                        static_cast<int>(itx - numbers.begin()) + 1};
            }
        }
        return {};
    }
};
