class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        unordered_map<int, int> dp;
        int ans = 1;

        for (int x : nums) {
            int use_plus_one = dp[x] + 1;
            int use_same = dp[x - 1] + 1;

            dp[x + 1] = max(dp[x + 1], use_plus_one);
            dp[x] = max(dp[x], use_same);

            ans = max({ans, dp[x], dp[x + 1]});
        }

        return ans;
    }
};