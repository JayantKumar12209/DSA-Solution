# Find the Minimum Possible Sum of a Beautiful Array

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

You are given positive integers `n` and `target`.

An array `nums` is **beautiful** if it meets the following conditions:

- `nums.length == n`.
- `nums` consists of pairwise **distinct** **positive** integers.
- There doesn't exist two **distinct** indices, `i` and `j`, in the range `[0, n - 1]`, such that `nums[i] + nums[j] == target`.

Return *the **minimum** possible sum that a beautiful array could have modulo* `109 + 7`.

 

Original
C++
 **Example 1:** 

```
Input: n = 2, target = 3
Output: 4
Explanation: We can see that nums = [1,3] is beautiful.
- The array nums has length n = 2.
- The array nums consists of pairwise distinct positive integers.
- There doesn't exist two distinct indices, i and j, with nums[i] + nums[j] == 3.
It can be proven that 4 is the minimum possible sum that a beautiful array could have.

```

 **Example 2:** 

```
Input: n = 3, target = 3
Output: 8
Explanation: We can see that nums = [1,3,4] is beautiful.
- The array nums has length n = 3.
- The array nums consists of pairwise distinct positive integers.
- There doesn't exist two distinct indices, i and j, with nums[i] + nums[j] == 3.
It can be proven that 8 is the minimum possible sum that a beautiful array could have.

```

 **Example 3:** 

```
Input: n = 1, target = 1
Output: 1
Explanation: We can see, that nums = [1] is beautiful.

```

 

 **Constraints:** 

- `1 <= n <= 109`
- `1 <= target <= 109`

## Solution

**Language:** C++  
**Runtime:** 0 ms  
**Memory:** 7.8 MB  
**Submitted:** 2026-12-30T15:42:22.660Z  

```cpp
class Solution {
    static long long sumRange(long long start, long long count) {
        return count * (2 * start + (count - 1)) / 2;
    }

public:
    long long minimumPossibleSum(int n, int target) {
        long long total = n;
        long long bound = target;

        long long prefixCount = min(total, bound / 2);
        long long suffixCount = total - prefixCount;

        long long prefixSum = sumRange(1, prefixCount);
        long long suffixSum = sumRange(bound, suffixCount);

        return prefixSum + suffixSum;
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/find-the-minimum-possible-sum-of-a-beautiful-array/)