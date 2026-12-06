class Solution {
public:
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> indegree, outdegree;

    vector<int> path;

    void dfs(int node) {
        while (!adj[node].empty()) {

            int next = adj[node].back();
            adj[node].pop_back();

            dfs(next);
        }

        path.push_back(node);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        // Step 1: Build directed graph
        for (auto &p : pairs) {

            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        // Step 2: Find starting node
        int start = pairs[0][0];

        for (auto &p : pairs) {

            int node = p[0];

            if (outdegree[node] - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        // Step 3: DFS using Hierholzer's algorithm
        dfs(start);

        // Step 4: Reverse path
        reverse(path.begin(), path.end());

        // Step 5: Convert nodes into pairs
        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {

            ans.push_back({
                path[i - 1],
                path[i]
            });
        }

        return ans;
    }
};
