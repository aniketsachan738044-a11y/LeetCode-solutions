class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg; // out - in

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            deg[p[0]]++;
            deg[p[1]]--;
        }

        int start = pairs[0][0];
        for (auto& [node, d] : deg) {
            if (d == 1) {
                start = node;
                break;
            }
        }

        vector<int> path, st;
        st.push_back(start);
        while (!st.empty()) {
            int u = st.back();
            auto& nbrs = adj[u];
            if (nbrs.empty()) {
                path.push_back(u);
                st.pop_back();
            } else {
                int v = nbrs.back();
                nbrs.pop_back();
                st.push_back(v);
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> res;
        res.reserve(pairs.size());
        for (int i = 0; i + 1 < (int)path.size(); i++) {
            res.push_back({path[i], path[i + 1]});
        }
        return res;
    }
};