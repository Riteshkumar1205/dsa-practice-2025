class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }
        int totalGroups = nextGroupId;

        vector<vector<int>> itemGraph(n);
        vector<int> itemInDegree(n, 0);

        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupInDegree(totalGroups, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemInDegree[curr]++;

                int gPrev = group[prev];
                int gCurr = group[curr];
                if (gPrev != gCurr) {
                    groupGraph[gPrev].push_back(gCurr);
                    groupInDegree[gCurr]++;
                }
            }
        }

        auto topoSort = [](const vector<vector<int>>& graph, vector<int>& inDegree, int nodeCount) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < nodeCount; ++i) {
                if (inDegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(nodeCount);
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

            if (static_cast<int>(order.size()) != nodeCount) {
                return {};
            }
            return order;
        };

        vector<int> groupOrder = topoSort(groupGraph, groupInDegree, totalGroups);
        if (groupOrder.empty()) return {};

        vector<int> itemOrder = topoSort(itemGraph, itemInDegree, n);
        if (itemOrder.empty()) return {};

        vector<vector<int>> groupedItems(totalGroups);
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