class Solution {
public:
    int flipLights(int n, int presses) {
        set<vector<int>> st;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            vector<int> bulbs(n, 1);

            for (int i = 0; i < n; i++) {
                if (mask & 1) bulbs[i] ^= 1;
                if (mask & 2 && (i + 1) % 2 == 0) bulbs[i] ^= 1;
                if (mask & 4 && (i + 1) % 2 == 1) bulbs[i] ^= 1;
                if (mask & 8 && (i + 1) % 3 == 1) bulbs[i] ^= 1;
            }

            st.insert(bulbs);
        }

        return st.size();
    }
};