class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);   // last index of each letter
        long long cur = 0, total = 0;

        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            cur += i - last[c];     // substrings that gain a new distinct char
            total += cur;           // add all substrings ending at i
            last[c] = i;
        }
        return total;
    }
};