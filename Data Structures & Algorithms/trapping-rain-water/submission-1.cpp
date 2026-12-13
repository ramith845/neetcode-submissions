class Solution {
   public:
    int trap(vector<int>& height) {
        int capacity = 0;
        size_t n = height.size();
        for (size_t i = 0; i < n; i++) {
            if (i == 0 || i == n - 1) {
                continue;
            }
            int leftwall = 0;
            for (size_t j = 0; j < i; j++) {
                leftwall = std::max(leftwall, height[j]);
            }

            int rightwall = 0;
            for (size_t k = i + 1; k < n; k++) {
                rightwall = std::max(rightwall, height[k]);
            }

            capacity += std::max(std::min(leftwall, rightwall) - height[i], 0);
        }
        return capacity;
    }
};
