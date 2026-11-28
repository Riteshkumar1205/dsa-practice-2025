class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, long long budget) {
        int n = static_cast<int>(items.size());
        long long min_price = items[0][1];
        vector<long long> factor_cnt(n + 1, 0);

        for (const auto& item : items) {
            int f = item[0];
            long long p = item[1];
            min_price = min(min_price, p);
            if (f <= n) {
                factor_cnt[f]++;
            }
        }

        vector<long long> multiples_cnt = factor_cnt;
        for (int d = 1; d <= n; ++d) {
            for (int m = 2 * d; m <= n; m += d) {
                multiples_cnt[d] += factor_cnt[m];
            }
        }

        struct Batch {
            long long price;
            long long count;
        };
        vector<Batch> batches;
        batches.reserve(n);

        for (const auto& item : items) {
            int f = item[0];
            long long p = item[1];
            long long gain = multiples_cnt[f] - 1;
            if (gain > 0 && p < 2LL * min_price) {
                batches.push_back({p, gain});
            }
        }

        sort(batches.begin(), batches.end(), [](const Batch& a, const Batch& b) {
            return a.price < b.price;
        });

        long long total_items = 0;
        long long rem_budget = budget;

        for (const auto& batch : batches) {
            if (rem_budget < batch.price) {
                break;
            }
            long long take = min(batch.count, rem_budget / batch.price);
            total_items += 2LL * take;
            rem_budget -= take * batch.price;
        }

        total_items += rem_budget / min_price;
        return total_items;
    }
};