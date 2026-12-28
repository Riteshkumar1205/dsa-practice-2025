class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l] += 1;
                diff[r + 1] -= 1;
            }
        }

        int added = 0;
        int cur = 0;
        int i = 0;

        while (i < n) {
            cur += diff[i];
            if (cur > 0) {
                ++i;
                continue;
            }

            ++added;
            int covered_until = min(n - 1, i + 2);

            int next_i = i + 1;
            while (next_i <= covered_until) {
                cur += diff[next_i];
                ++next_i;
            }
            i = next_i;
        }

        return added;
    }
};