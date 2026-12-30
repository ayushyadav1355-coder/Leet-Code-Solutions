class Solution {
public:
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> adj(n);
        vector<bool> suspicious(n, false);

        // Build graph
        for (auto &e : invocations) {
            adj[e[0]].push_back(e[1]);
        }

        // Find all suspicious methods using DFS
        function<void(int)> dfs = [&](int u) {
            suspicious[u] = true;

            for (int v : adj[u]) {
                if (!suspicious[v]) {
                    dfs(v);
                }
            }
        };

        dfs(k);

        // Check if any non-suspicious method invokes a suspicious method
        for (auto &e : invocations) {
            if (!suspicious[e[0]] && suspicious[e[1]]) {
                vector<int> ans;

                for (int i = 0; i < n; i++) {
                    ans.push_back(i);
                }

                return ans;
            }
        }

        // Return non-suspicious methods
        vector<int> ans;

        for (int i = 0; i < n; i++) {
            if (!suspicious[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};