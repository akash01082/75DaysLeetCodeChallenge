class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNum(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }
        long long total = prefCost[n];

        const long long INF = LLONG_MAX / 2;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        for (int j = 1; j <= n; j++) {
            for (int i = 0; i < j; i++) {
                long long cand = dp[i]
                    + prefNum[j] * (prefCost[j] - prefCost[i])
                    + (long long)k * (total - prefCost[i]);
                dp[j] = min(dp[j], cand);
            }
        }
        return dp[n];
    }
};