class Solution {
    vector<int> parent;
    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
        
        vector<bool> ans;
        ans.reserve(requests.size());
        
        for (const auto& req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);
            
            if (u == v) {
                ans.push_back(true);
                continue;
            }
            
            bool valid = true;
            for (const auto& res : restrictions) {
                int x = find(res[0]);
                int y = find(res[1]);
                if ((x == u && y == v) || (x == v && y == u)) {
                    valid = false;
                    break;
                }
            }
            
            if (valid) {
                parent[u] = v;
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }
        
        return ans;
    }
};