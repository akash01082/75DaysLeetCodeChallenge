class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();

        // dp is taken by value, so the original grid stays unchanged
        auto count = [m, n](vector<vector<int>> dp) {
            int total = 0;
            for (int i = m - 2; i >= 0; i--) {
                for (int j = 1; j < n - 1; j++) {
                    if (dp[i][j] == 0) continue;

                    // height is limited by the shortest of the three below
                    dp[i][j] = 1 + min({dp[i+1][j-1],
                                        dp[i+1][j],
                                        dp[i+1][j+1]});

                    total += dp[i][j] - 1;  // heights 2..dp[i][j]
                }
            }
            return total;
        };

        int result = count(grid);           // pyramids
        reverse(grid.begin(), grid.end());  // flip rows
        result += count(grid);              // inverse pyramids
        reverse(grid.begin(), grid.end());  // restore input

        return result;
    }
};