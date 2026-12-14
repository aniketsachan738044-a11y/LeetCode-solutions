class Solution {
    int countUpright(vector<vector<int>> g) {   // passed by value: used as dp table
        int m = g.size(), n = g[0].size();
        int total = 0;

        for (int i = m - 2; i >= 0; i--) {
            for (int j = 1; j < n - 1; j++) {
                if (g[i][j] == 0) continue;

                g[i][j] = min({g[i+1][j-1], g[i+1][j], g[i+1][j+1]}) + 1;
                total += g[i][j] - 1;
            }
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = countUpright(grid);
        reverse(grid.begin(), grid.end());
        ans += countUpright(grid);
        return ans;
    }
};