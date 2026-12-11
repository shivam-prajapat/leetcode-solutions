class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size();
        int n = t.size();
        if (m > n) return false;
        
        vector<int> pref(m + 1, n + 1);
        pref[0] = 0;
        int j = 0;
        for (int i = 0; i < m; ++i) {
            while (j < n && t[j] != s[i]) {
                ++j;
            }
            if (j == n) break;
            pref[i + 1] = ++j;
        }
        
        if (pref[m] <= n) return true;
        
        vector<int> suff(m + 1, -1);
        suff[m] = n;
        j = n - 1;
        for (int i = m - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j < 0) break;
            suff[i] = j--;
        }
        
        for (int i = 0; i < m; ++i) {
            if (pref[i] < suff[i + 1]) {
                return true;
            }
        }
        
        return false;
    }
};