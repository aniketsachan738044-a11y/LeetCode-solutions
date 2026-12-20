class Solution {
public:
    // Sum of the maximums of all subarrays, in O(n)
    long long sumOfMax(const vector<long long>& a) {
        int n = a.size();
        vector<long long> cur(n);   // cur[i] = sum of max over all subarrays ending at i
        stack<int> st;              // indices with strictly decreasing values
        long long total = 0;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && a[st.top()] <= a[i]) st.pop();

            if (st.empty()) {
                cur[i] = a[i] * (i + 1);
            } else {
                int j = st.top();
                cur[i] = cur[j] + a[i] * (i - j);
            }
            st.push(i);
            total += cur[i];
        }
        return total;
    }

    long long subArrayRanges(vector<int>& nums) {
        vector<long long> a(nums.begin(), nums.end());
        vector<long long> neg(a.size());
        for (int i = 0; i < (int)a.size(); i++) neg[i] = -a[i];

        // sum(max) - sum(min), where sum(min) = -sumOfMax(neg)
        return sumOfMax(a) + sumOfMax(neg);
    }
};