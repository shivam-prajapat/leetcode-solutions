class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n1 = s1.size();
        int n2 = s2.size();
        int stride = n2 + 1;
        vector<bitset<2000>> vis((n1 + 1) * stride);

        auto dfs = [&](auto&& self, int i, int j, int diff) -> bool {
            if (i == n1 && j == n2) {
                return diff == 0;
            }
            int idx = i * stride + j;
            if (vis[idx].test(diff + 1000)) {
                return false;
            }
            vis[idx].set(diff + 1000);

            if (diff == 0) {
                if (i == n1 || j == n2) {
                    return false;
                }
                if (isdigit(s1[i])) {
                    int val = 0;
                    for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                        val = val * 10 + (s1[k] - '0');
                        if (self(self, k + 1, j, val)) return true;
                    }
                    return false;
                }
                if (isdigit(s2[j])) {
                    int val = 0;
                    for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                        val = val * 10 + (s2[k] - '0');
                        if (self(self, i, k + 1, -val)) return true;
                    }
                    return false;
                }
                return s1[i] == s2[j] && self(self, i + 1, j + 1, 0);
            }

            if (diff < 0) {
                if (i == n1) return false;
                if (isdigit(s1[i])) {
                    int val = 0;
                    for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                        val = val * 10 + (s1[k] - '0');
                        if (self(self, k + 1, j, diff + val)) return true;
                    }
                    return false;
                }
                return self(self, i + 1, j, diff + 1);
            }

            if (j == n2) return false;
            if (isdigit(s2[j])) {
                int val = 0;
                for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) return true;
                }
                return false;
            }
            return self(self, i, j + 1, diff - 1);
        };

        return dfs(dfs, 0, 0, 0);
    }
};