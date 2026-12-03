class Solution {
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indeg, int k) {
        queue<int> q;
        for (int i = 0; i < k; i++)
            if (indeg[i] == 0) q.push(i);

        vector<int> order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return (int)order.size() == k ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Step 1: give each ungrouped item its own group
        int g = m;
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = g++;

        // Step 2: build item graph and group graph
        vector<vector<int>> itemAdj(n), groupAdj(g);
        vector<int> itemIn(n, 0), groupIn(g, 0);

        for (int i = 0; i < n; i++) {
            for (int p : beforeItems[i]) {
                itemAdj[p].push_back(i);
                itemIn[i]++;
                if (group[p] != group[i]) {
                    groupAdj[group[p]].push_back(group[i]);
                    groupIn[group[i]]++;
                }
            }
        }

        // Step 3: topo sort both
        vector<int> itemOrder = topoSort(itemAdj, itemIn, n);
        vector<int> groupOrder = topoSort(groupAdj, groupIn, g);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        // Step 4: bucket items by group (keeps valid order within group)
        vector<vector<int>> buckets(g);
        for (int item : itemOrder)
            buckets[group[item]].push_back(item);

        // Step 5: concatenate in group order
        vector<int> result;
        for (int gr : groupOrder)
            for (int item : buckets[gr])
                result.push_back(item);

        return result;
    }
};