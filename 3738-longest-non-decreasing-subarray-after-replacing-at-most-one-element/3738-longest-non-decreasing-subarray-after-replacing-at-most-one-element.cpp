
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        int count = 1, maxCount = 1;

        // Your original counting logic
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                count++;
            } else {
                count = 1;
            }

            left[i] = count;
            maxCount = max(maxCount, count);
        }

        count = 1;

        // Count from right to left
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                count++;
            } else {
                count = 1;
            }

            right[i] = count;
        }

        // Try replacing each element
        for (int i = 0; i < n; i++) {
            int l = (i > 0) ? left[i - 1] : 0;
            int r = (i < n - 1) ? right[i + 1] : 0;

            maxCount = max(maxCount, l + 1);
            maxCount = max(maxCount, r + 1);

            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {
                maxCount = max(maxCount, l + 1 + r);
            }
        }

        return maxCount;
    }
};
