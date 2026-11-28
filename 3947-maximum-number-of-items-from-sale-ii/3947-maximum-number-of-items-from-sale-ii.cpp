class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int max_f = 0;
        for (int i = 0; i < n; ++i) {
            max_f = max(max_f, items[i][0]);
        }

        vector<int> d(n, 0);
        if (max_f <= 2000000) {
            vector<int> freq(max_f + 1, 0);
            for (int i = 0; i < n; ++i) {
                freq[items[i][0]]++;
            }
            vector<int> div_cnt(max_f + 1, 0);
            for (int f = 1; f <= max_f; ++f) {
                if (freq[f] == 0) continue;
                for (int m = f; m <= max_f; m += f) {
                    div_cnt[f] += freq[m];
                }
            }
            for (int i = 0; i < n; ++i) {
                d[i] = div_cnt[items[i][0]] - 1;
            }
        } else {
            unordered_map<int, int> freq;
            freq.reserve(n);
            for (int i = 0; i < n; ++i) {
                freq[items[i][0]]++;
            }
            vector<pair<int, int>> uniq(freq.begin(), freq.end());
            sort(uniq.begin(), uniq.end());
            int u = uniq.size();
            unordered_map<int, int> div_cnt;
            div_cnt.reserve(u);
            for (int a = 0; a < u; ++a) {
                int f1 = uniq[a].first;
                int cnt = 0;
                if (max_f / f1 < u - a) {
                    for (int m = f1; m <= max_f; m += f1) {
                        auto it = freq.find(m);
                        if (it != freq.end()) {
                            cnt += it->second;
                        }
                    }
                } else {
                    for (int b = a; b < u; ++b) {
                        if (uniq[b].first % f1 == 0) {
                            cnt += uniq[b].second;
                        }
                    }
                }
                div_cnt[f1] = cnt - 1;
            }
            for (int i = 0; i < n; ++i) {
                d[i] = div_cnt[items[i][0]];
            }
        }

        vector<pair<long long, int>> sorted_items(n);
        for (int i = 0; i < n; ++i) {
            sorted_items[i] = {items[i][1], d[i]};
        }
        sort(sorted_items.begin(), sorted_items.end());

        long long p_min = sorted_items[0].first;
        long long rem = budget;
        long long bonus_copies = 0;

        for (int i = 0; i < n; ++i) {
            long long p = sorted_items[i].first;
            int cap = sorted_items[i].second;
            if (p > 2 * p_min || rem < p) {
                break;
            }
            long long take = min((long long)cap, rem / p);
            bonus_copies += take;
            rem -= take * p;
        }

        long long ans = 2 * bonus_copies + rem / p_min;
        return (int)ans;
    }
};