class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = INT_MAX;

        // pre[i]: first free index in t after matching s[0..i-1] from the left
        vector<int> pre(n + 1, INF);
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;
            j++;
            pre[i + 1] = j;
        }

        // suf[i]: latest start index in t such that s[i..] matches from the right
        vector<int> suf(n + 1, -1);
        suf[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
            j--;
        }

        // try replacing each index i (replacing with the same letter covers "no change")
        for (int i = 0; i < n; i++) {
            if (pre[i] != INF && suf[i + 1] != -1 && pre[i] < suf[i + 1])
                return true;
        }
        return false;
    }
};