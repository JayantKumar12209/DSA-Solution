# Count Valid Suffix Sorts II

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)

## Problem

You are given two integer arrays `nums` and `target` of lengths `n` and `m`, respectively, where `n <= m`.

For each index `i`, consider sorting the **suffix** `nums[i..n - 1]` of the original array in **non-increasing order**.

Return an integer array `ans` of length `m - n + 1`, where `ans[k]` is the number of indices `i` for which the resulting array equals `target[k..k + n - 1]`.

A **suffix** of an array is a subarray that begins at any index and extends to its end.

 

Original
C++
 **Example 1:** 

 **Input:** nums = [2,2,3], target = [2,2,3,2,1,3,2,2]

 **Output:** [1,1,0,0,0,1]

 **Explanation:** 

Sorting the suffix starting at indices 0, 1, and 2 produces `[3, 2, 2]`, `[2, 3, 2]`, and `[2, 2, 3]`, respectively.

- `k = 0`: `[2, 2, 3]` is produced by `i = 2`.
- `k = 1`: `[2, 3, 2]` is produced by `i = 1`.
- `k = 2, 3, 4`: None of the corresponding subarrays can be produced.
- `k = 5`: `[3, 2, 2]` is produced by `i = 0`.

Therefore, the answer is `[1, 1, 0, 0, 0, 1]`.

 **Example 2:** 

 **Input:** nums = [5,6,5], target = [5,6,5,5,6,5]

 **Output:** [2,1,0,2]

 **Explanation:** 

Sorting the suffix starting at index 0 produces `[6, 5, 5]`, while starting at either index 1 or 2 produces `[5, 6, 5]`.

- `k = 0`: `[5, 6, 5]` is produced by `i = 1` and `i = 2`.
- `k = 1`: `[6, 5, 5]` is produced by `i = 0`.
- `k = 2`: `[5, 5, 6]` cannot be produced.
- `k = 3`: `[5, 6, 5]` is produced by `i = 1` and `i = 2`.

Therefore, the answer is `[2, 1, 0, 2]`.

 

 **Constraints:** 

- `n == nums.length`
- `m == target.length`
- `1 <= n <= m <= 105`
- `1 <= nums[i], target[i] <= 105`

## Solution

**Language:** C++  
**Runtime:** 299 ms (beats 49.29%)  
**Memory:** 305.8 MB (beats 46.66%)  
**Submitted:** 2026-12-30T16:02:48.839Z  

```cpp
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
```

---

[View on LeetCode](https://leetcode.com/problems/count-valid-suffix-sorts-ii/)