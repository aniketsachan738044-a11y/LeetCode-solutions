class Solution {
public:
    string a, b;
    int n, m;
    unordered_set<long long> failed;   // states already known to return false

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        long long key = ((long long)i * 41 + j) * 100000LL + (diff + 50000);
        if (failed.count(key)) return false;

        bool ok = false;

        if (i < n && isdigit(a[i])) {
            // s1 has a number: try every 1..3 digit prefix
            int num = 0;
            for (int k = i; k < n && isdigit(a[k]); k++) {
                num = num * 10 + (a[k] - '0');
                if (dfs(k + 1, j, diff + num)) { ok = true; break; }
            }
        } else if (j < m && isdigit(b[j])) {
            // s2 has a number
            int num = 0;
            for (int k = j; k < m && isdigit(b[k]); k++) {
                num = num * 10 + (b[k] - '0');
                if (dfs(i, k + 1, diff - num)) { ok = true; break; }
            }
        } else {
            // neither side is at a digit (letters or end of string)
            if (diff == 0) {
                if (i < n && j < m && a[i] == b[j])
                    ok = dfs(i + 1, j + 1, 0);
            } else if (diff > 0) {
                // s1 is ahead, so s2's letter is absorbed by s1's wildcard
                if (j < m) ok = dfs(i, j + 1, diff - 1);
            } else {
                // s2 is ahead, so s1's letter is absorbed by s2's wildcard
                if (i < n) ok = dfs(i + 1, j, diff + 1);
            }
        }

        if (!ok) failed.insert(key);
        return ok;
    }

    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2;
        n = a.size(); m = b.size();
        return dfs(0, 0, 0);
    }
};