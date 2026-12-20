class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        return sumOfExtremes(nums, true) - sumOfExtremes(nums, false);
    }

private:
    // isMax = true  -> sum of subarray maximums
    // isMax = false -> sum of subarray minimums
    long long sumOfExtremes(vector<int>& nums, bool isMax) {
        int n = nums.size();
        long long total = 0;
        vector<int> st; // stores indices

        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n ||
                    (isMax ? nums[st.back()] <= nums[i]
                           : nums[st.back()] >= nums[i]))) {
                int mid = st.back();
                st.pop_back();
                int leftBound = st.empty() ? -1 : st.back();

                long long left = mid - leftBound;
                long long right = i - mid;
                total += (long long)nums[mid] * left * right;
            }
            st.push_back(i);
        }
        return total;
    }
};