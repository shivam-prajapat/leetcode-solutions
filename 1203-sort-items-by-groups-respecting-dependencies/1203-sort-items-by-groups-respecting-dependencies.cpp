class Solution {
public:
    vector<int> topoSort(const vector<vector<int>>& graph, vector<int>& inDegree) {
        queue<int> q;
        for (int i = 0; i < inDegree.size(); ++i) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        vector<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : graph[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        return order.size() == inDegree.size() ? order : vector<int>{};
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroup = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroup++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<int> itemInDegree(n, 0);
        vector<vector<int>> groupGraph(nextGroup);
        vector<int> groupInDegree(nextGroup, 0);

        for (int i = 0; i < n; ++i) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemInDegree[i]++;
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupInDegree[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemGraph, itemInDegree);
        vector<int> groupOrder = topoSort(groupGraph, groupInDegree);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        vector<vector<int>> groupedItems(nextGroup);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};