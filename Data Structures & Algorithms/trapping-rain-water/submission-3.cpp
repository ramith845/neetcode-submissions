class Solution {
   public:
    int trap(vector<int>& height) {
        int capacity = 0;
        size_t n = height.size();
        if (n == 1 || n == 2) return 0;

        std::vector<int> leftwall(n);
        std::vector<int> rightwall(n);
        leftwall[0] = height[0];
        rightwall[n - 1] = height[n - 1];

        for (size_t i = 1; i < n; i++) {
            leftwall[i] = std::max(leftwall[i - 1], height[i - 1]);
        }

        for (size_t i = n - 2; i > 0; i--) {
            rightwall[i] = std::max(rightwall[i + 1], height[i + 1]);
        }

        for (size_t i = 0; i < n; i++) {
            capacity += std::max(std::min(leftwall[i], rightwall[i]) - height[i], 0);
        }
        return capacity;
    }
};
