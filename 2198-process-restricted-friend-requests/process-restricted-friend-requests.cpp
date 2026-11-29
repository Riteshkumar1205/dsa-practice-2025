class DSU {
public:
    vector<int> parent;
    vector<int> sz;

    DSU(int n) : parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return;
        if (sz[ra] < sz[rb]) swap(ra, rb);
        parent[rb] = ra;
        sz[ra] += sz[rb];
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int r1 = dsu.find(req[0]);
            int r2 = dsu.find(req[1]);

            if (r1 == r2) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;
            for (const auto& res : restrictions) {
                int rx = dsu.find(res[0]);
                int ry = dsu.find(res[1]);

                if ((rx == r1 && ry == r2) || (rx == r2 && ry == r1)) {
                    allowed = false;
                    break;
                }
            }

            ans.push_back(allowed);
            if (allowed) {
                dsu.unite(r1, r2);
            }
        }

        return ans;
    }
};