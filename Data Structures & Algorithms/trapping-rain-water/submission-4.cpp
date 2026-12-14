class Solution {
   public:
    int trap(vector<int>& height) {
        int capacity = 0;
        size_t n = height.size();
        if (n == 1 || n == 2) return 0;

        size_t left = 0;
        size_t right = n - 1;
        int leftwall = height[0];
        int rightwall = height[n - 1];

        while (left < right) {
            if (leftwall < rightwall) {
                left++;
                leftwall = std::max(leftwall, height[left]);
                capacity += leftwall - height[left];
            } else {
                right--;
                rightwall = std::max(rightwall, height[right]);
                capacity += rightwall - height[right];
            }
        }
        return capacity;
    }
};
