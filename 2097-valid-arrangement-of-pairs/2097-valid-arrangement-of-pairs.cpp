class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> out_deg, in_deg;
        adj.reserve(n);
        out_deg.reserve(n);
        in_deg.reserve(n);

        for (const auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            out_deg[p[0]]++;
            in_deg[p[1]]++;
        }

        int start_node = pairs[0][0];
        for (const auto& [node, deg] : out_deg) {
            if (deg - in_deg[node] == 1) {
                start_node = node;
                break;
            }
        }

        vector<int> path;
        path.reserve(n + 1);
        vector<int> st = {start_node};

        while (!st.empty()) {
            int u = st.back();
            auto& neighbors = adj[u];
            if (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());
        vector<vector<int>> ans;
        ans.reserve(n);
        for (int i = 0; i < n; ++i) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};