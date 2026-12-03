class Solution {
public:
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);  // path compression
        return parent[x];
    }

    void unite(int a, int b) {
        int pa = find(a), pb = find(b);
        if (pa != pb) parent[pa] = pb;
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        // 1. Build connected components
        for (auto& p : pairs) unite(p[0], p[1]);

        // 2. Collect indices belonging to each component
        vector<vector<int>> groups(n);
        for (int i = 0; i < n; i++) groups[find(i)].push_back(i);

        // 3. For each component, sort its characters and
        //    assign them back to its (already ascending) indices
        for (auto& idxs : groups) {
            if (idxs.size() <= 1) continue;
            string chars;
            for (int i : idxs) chars += s[i];
            sort(chars.begin(), chars.end());
            for (int k = 0; k < idxs.size(); k++) s[idxs[k]] = chars[k];
        }

        return s;
    }
};