class Solution {
public:
    vector<int> countSuffix(vector<int>& nums, vector<int>& target) {
        int n = static_cast<int>(nums.size());
        int m = static_cast<int>(target.size());
        int numWindows = m - n + 1;
        vector<int> ans(numWindows, 0);

        // 1. Z-algorithm to get LCP of nums and target[k..] for every k
        int combLen = n + 1 + m;
        vector<int> comb(combLen);
        for (int i = 0; i < n; ++i) comb[i] = nums[i];
        comb[n] = -1; // separator not present in constraints (1..1e5)
        for (int i = 0; i < m; ++i) comb[n + 1 + i] = target[i];

        vector<int> z(combLen, 0);
        int l = 0, r = 0;
        for (int i = 1; i < combLen; ++i) {
            if (i <= r) {
                z[i] = min(r - i + 1, z[i - l]);
            }
            while (i + z[i] < combLen && comb[z[i]] == comb[i + z[i]]) {
                ++z[i];
            }
            if (i + z[i] - 1 > r) {
                l = i;
                r = i + z[i] - 1;
            }
        }

        // 2. Length of non-increasing subarray ending at each index in target
        vector<int> decLen(m, 1);
        for (int i = 1; i < m; ++i) {
            if (target[i] <= target[i - 1]) {
                decLen[i] = decLen[i - 1] + 1;
            }
        }

        // 3. Sliding window frequency balance check (values are in 1..1e5)
        const int MAX_VAL = 100000;
        vector<int> diff(MAX_VAL + 1, 0);
        int mismatches = 0;

        auto adjust = [&](int val, int delta) {
            if (diff[val] == 0) ++mismatches;
            diff[val] += delta;
            if (diff[val] == 0) --mismatches;
        };

        for (int x : nums) adjust(x, 1);
        for (int i = 0; i < n; ++i) adjust(target[i], -1);

        for (int k = 0; k < numWindows; ++k) {
            if (mismatches == 0) {
                int lcp = z[n + 1 + k];
                int maxStart = min(lcp, n - 1);
                int sLen = min(n, decLen[k + n - 1]);
                int minStart = n - sLen;
                if (minStart <= maxStart) {
                    ans[k] = maxStart - minStart + 1;
                }
            }

            if (k + n < m) {
                adjust(target[k], 1);
                adjust(target[k + n], -1);
            }
        }

        return ans;
    }
};