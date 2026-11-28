class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<long long> cnt(n + 1, 0), mult(n + 1, 0);
        for (auto& it : items) cnt[it[0]]++;
        // mult[f] = number of items whose factor is a multiple of f
        for (int f = 1; f <= n; f++)
            for (int m = f; m <= n; m += f)
                mult[f] += cnt[m];

        // each purchased copy of item i can give a free copy for at most d_i other items
        vector<pair<long long, long long>> v; // (price, d)
        long long pmin = LLONG_MAX;
        for (auto& it : items) {
            long long d = mult[it[0]] - 1;
            v.push_back({it[1], d});
            pmin = min(pmin, (long long)it[1]);
        }
        sort(v.begin(), v.end());

        long long B = budget, ans = 0;
        for (auto& [p, d] : v) {
            if (p >= 2 * pmin) break;      // a "double" copy no better than 2 cheapest copies
            long long t = min(d, B / p);
            B -= t * p;
            ans += 2 * t;
            if (t < d) break;              // can't afford more doubles
        }
        ans += B / pmin;                   // spend the rest on the cheapest item
        return (int)ans;
    }
};