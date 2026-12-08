class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long total = 0;
        for (int x : nums) total += x;

        long long leftSum = 0;
        long long best = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];

            long long leftAvg = leftSum / (i + 1);

            int rightCount = n - i - 1;
            long long rightAvg = 0;
            if (rightCount > 0)
                rightAvg = (total - leftSum) / rightCount;

            long long diff = llabs(leftAvg - rightAvg);

            if (diff < best) {
                best = diff;
                ans = i;
            }
        }
        return ans;
    }
};