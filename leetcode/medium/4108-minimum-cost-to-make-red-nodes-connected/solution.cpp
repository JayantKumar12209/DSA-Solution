 class Solution {
public:
    long long minCost(int n, string colors, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        // Iterative post-order traversal to avoid stack overflow on skewed trees (n <= 1e5)
        vector<int> parent(n, -1);
        vector<int> order;
        order.reserve(n);
        order.push_back(0);

        for (int i = 0; i < n; ++i) {
            int u = order[i];
            for (int v : adj[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order.push_back(v);
            }
        }

        vector<long long> subSize(n, 1);
        vector<long long> clearAll(n, 0); // make entire subtree Blue
        vector<long long> keepRoot(n, 0); // valid red component rooted at u

        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            long long childrenClear = 0;
            long long childrenBest = 0;

            for (int v : adj[u]) {
                if (v == parent[u]) continue;
                subSize[u] += subSize[v];
                childrenClear += clearAll[v];
                childrenBest += min(clearAll[v], keepRoot[v]);
            }

            if (colors[u] == 'R') {
                clearAll[u] = childrenClear + subSize[u];
                keepRoot[u] = childrenBest;
            } else {
                clearAll[u] = childrenClear;
                keepRoot[u] = childrenBest + subSize[u];
            }
        }

        long long totalClear = clearAll[0];
        long long best = totalClear;

        for (int u = 0; u < n; ++u) {
            long long candidate = keepRoot[u] + (totalClear - clearAll[u]);
            best = min(best, candidate);
        }

        return best;
    }
};