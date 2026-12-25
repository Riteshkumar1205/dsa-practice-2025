class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();

        int dropLargestTwo = nums[n - 3] - nums[0];
        int dropSmallestTwo = nums[n - 1] - nums[2];
        int dropBothEnds = nums[n - 2] - nums[1];

        return min({dropLargestTwo, dropSmallestTwo, dropBothEnds});
    }
};