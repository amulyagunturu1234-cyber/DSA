class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& graph, vector<int>& indegree) {
        int n = graph.size();
        vector<int> order;
        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indegree[i] == 0) q.push(i);

        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : graph[u])
                if (--indegree[v] == 0) q.push(v);
        }
        return order.size() == n ? order : vector<int>();
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Give ungrouped items their own unique group
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        // 2. Build graphs
        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemIndeg(n, 0), groupIndeg(m, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndeg[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        // 3. Topological sort on both levels
        vector<int> itemOrder = topoSort(itemGraph, itemIndeg);
        vector<int> groupOrder = topoSort(groupGraph, groupIndeg);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        // 4. Bucket items by group (preserving item topo order)
        vector<vector<int>> groupItems(m);
        for (int item : itemOrder)
            groupItems[group[item]].push_back(item);

        // 5. Output in group topo order
        vector<int> res;
        for (int g : groupOrder)
            for (int item : groupItems[g])
                res.push_back(item);

        return res;
    }
};