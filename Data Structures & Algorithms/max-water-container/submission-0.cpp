class Solution {
   public:
    int maxArea(vector<int>& heights) {
        int n = heights.size();
        int left = 0;
        int right = n - 1;
        int area = 0;
        while (left < right) {
            area = std::max(area, (right - left) * std::min(heights[left], heights[right]));
            if (heights[left] < heights[right])
                left++;
            else
                right--;
        }

        return area;
    }
};
