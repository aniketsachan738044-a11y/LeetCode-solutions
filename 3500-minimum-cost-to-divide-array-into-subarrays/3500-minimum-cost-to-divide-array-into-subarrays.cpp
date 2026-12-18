class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> S(n + 1, 0), C(n + 1, 0);
        for (int i = 0; i < n; i++) {
            S[i + 1] = S[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                long long val = dp[j] + S[i] * (C[i] - C[j]) + (long long)k * (C[n] - C[j]);
                dp[i] = min(dp[i], val);
            }
        }
        return dp[n];
    }
};