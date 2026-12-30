class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> freq;

        // Pass 1: count each string
        for (const string& s : arr) {
            freq[s]++;
        }

        // Pass 2: find the kth distinct string in order
        for (const string& s : arr) {
            if (freq[s] == 1 && --k == 0) {
                return s;
            }
        }

        return "";
    }
};