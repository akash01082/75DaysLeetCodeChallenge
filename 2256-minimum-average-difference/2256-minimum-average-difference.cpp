class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long total = 0;
        for (int x : nums) total += x;

        long long prefix = 0;
        long long minDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            prefix += nums[i];

            long long leftCount = i + 1;
            long long rightCount = n - i - 1;

            long long leftAvg = prefix / leftCount;
            long long rightAvg = (rightCount == 0) ? 0 : (total - prefix) / rightCount;

            long long diff = llabs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};