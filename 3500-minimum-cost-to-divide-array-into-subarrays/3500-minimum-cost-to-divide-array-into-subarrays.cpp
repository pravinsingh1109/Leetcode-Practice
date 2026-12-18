class Solution {
    const long long INF = 4e18;

    struct Line {
        long long m, b;
        long long get(long long x) {
            return m * x + b;
        }
    };

    vector<Line> tree;
    vector<bool> used;
    vector<long long> xs;

    void add(Line nw, int node, int l, int r) {
        if (!used[node]) {
            tree[node] = nw;
            used[node] = true;
            return;
        }

        int mid = (l + r) / 2;

        bool left = nw.get(xs[l]) < tree[node].get(xs[l]);
        bool middle = nw.get(xs[mid]) < tree[node].get(xs[mid]);

        if (middle) swap(tree[node], nw);

        if (l == r) return;

        if (left != middle)
            add(nw, node * 2, l, mid);
        else
            add(nw, node * 2 + 1, mid + 1, r);
    }

    long long query(int pos, int node, int l, int r) {
        long long ans = used[node] ? tree[node].get(xs[pos]) : INF;

        if (l == r) return ans;

        int mid = (l + r) / 2;

        if (pos <= mid)
            return min(ans, query(pos, node * 2, l, mid));

        return min(ans, query(pos, node * 2 + 1, mid + 1, r));
    }

public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> p(n + 1, 0), c(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            p[i] = p[i - 1] + nums[i - 1];
            c[i] = c[i - 1] + cost[i - 1];
        }

        vector<long long> prev(n + 1, INF), curr(n + 1, INF);
        prev[0] = 0;

        long long ans = INF;

        for (int g = 1; g <= n; g++) {
            xs.clear();

            for (int i = g; i <= n; i++)
                xs.push_back(p[i] + 1LL * k * g);

            int m = xs.size();

            tree.assign(4 * m + 5, {0, 0});
            used.assign(4 * m + 5, false);

            fill(curr.begin(), curr.end(), INF);

            add({-c[g - 1], prev[g - 1]}, 1, 0, m - 1);

            for (int i = g; i <= n; i++) {
                int pos = i - g;

                curr[i] = 1LL * (p[i] + 1LL * k * g) * c[i]
                        + query(pos, 1, 0, m - 1);

                if (i < n && prev[i] < INF) {
                    add({-c[i], prev[i]}, 1, 0, m - 1);
                }
            }

            ans = min(ans, curr[n]);
            swap(prev, curr);
        }

        return ans;
    }
};