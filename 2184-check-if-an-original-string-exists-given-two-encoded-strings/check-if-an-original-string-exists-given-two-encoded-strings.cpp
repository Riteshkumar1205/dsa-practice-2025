class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n1 = static_cast<int>(s1.size());
        int n2 = static_cast<int>(s2.size());
        constexpr int OFFSET = 1000;
        constexpr int DIFF_SIZE = 2001;

        vector<uint8_t> memo(static_cast<size_t>(n1 + 1) * (n2 + 1) * DIFF_SIZE, 0);

        auto idx = [&](int i, int j, int diff) -> size_t {
            return (static_cast<size_t>(i) * (n2 + 1) + j) * DIFF_SIZE + (diff + OFFSET);
        };

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n1 && j == n2) {
                return diff == 0;
            }

            uint8_t& state = memo[idx(i, j, diff)];
            if (state != 0) {
                return state == 2;
            }

            bool ans = false;

            if (i < n1 && isdigit(static_cast<unsigned char>(s1[i]))) {
                int val = 0;
                for (int k = i; k < n1 && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + val)) {
                        ans = true;
                        break;
                    }
                }
            }
            else if (j < n2 && isdigit(static_cast<unsigned char>(s2[j]))) {
                int val = 0;
                for (int k = j; k < n2 && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) {
                        ans = true;
                        break;
                    }
                }
            }
            else if (diff > 0) {
                if (j < n2) {
                    ans = self(self, i, j + 1, diff - 1);
                }
            }
            else if (diff < 0) {
                if (i < n1) {
                    ans = self(self, i + 1, j, diff + 1);
                }
            }
            else {
                if (i < n1 && j < n2 && s1[i] == s2[j]) {
                    ans = self(self, i + 1, j + 1, 0);
                }
            }

            state = ans ? 2 : 1;
            return ans;
        };

        return dfs(dfs, 0, 0, 0);
    }
};