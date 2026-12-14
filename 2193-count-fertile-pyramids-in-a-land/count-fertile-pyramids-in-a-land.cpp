class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        int total = 0;

        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) continue;

                int down = (r + 1 < m) ? dp[r + 1][c] : 0;
                int downLeft = (r + 1 < m && c - 1 >= 0) ? dp[r + 1][c - 1] : 0;
                int downRight = (r + 1 < m && c + 1 < n) ? dp[r + 1][c + 1] : 0;

                dp[r][c] = 1 + min({downLeft, down, downRight});
                if (dp[r][c] > 1) {
                    total += dp[r][c] - 1;
                }
            }
        }

        vector<vector<int>> invDp(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) continue;

                int up = (r - 1 >= 0) ? invDp[r - 1][c] : 0;
                int upLeft = (r - 1 >= 0 && c - 1 >= 0) ? invDp[r - 1][c - 1] : 0;
                int upRight = (r - 1 >= 0 && c + 1 < n) ? invDp[r - 1][c + 1] : 0;

                invDp[r][c] = 1 + min({upLeft, up, upRight});
                if (invDp[r][c] > 1) {
                    total += invDp[r][c] - 1;
                }
            }
        }

        return total;
    }
};