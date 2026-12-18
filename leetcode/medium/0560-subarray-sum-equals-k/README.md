# Subarray Sum Equals K

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an array of integers `nums` and an integer `k`, return *the total number of subarrays whose sum equals to* `k`.

A subarray is a contiguous **non-empty** sequence of elements within an array.

 

Original
C++
 **Example 1:** 

```
Input: nums = [1,1,1], k = 2
Output: 2

```

 **Example 2:** 

```
Input: nums = [1,2,3], k = 3
Output: 2

```

 

 **Constraints:** 

- `1 <= nums.length <= 2 * 104`
- `-1000 <= nums[i] <= 1000`
- `-107 <= k <= 107`

## Solution

**Language:** C++  
**Runtime:** 42 ms (beats 73.49%)  
**Memory:** 45.3 MB (beats 56.65%)  
**Submitted:** 2026-12-18T17:42:47.379Z  

```cpp
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        //approach : variable sliding window
        //expand the window size until equals to k then count++ and shrink from left
        //subarray is contiguous so sliding window can be a good choice
        //left se shrink bhi to krna hai, tabhi to nayi window milegi jiska sum k ke equal hoga
        //my approach was wrong because numbers can be negative and shrinking can became larger than k so better approach is unordered map use krte hain, prefixSum nikalte jate aur jaha k ke equal aaua uska count rakhte jate for every mapping of a number as (prefixSum - k).i.e if we found a number which sum with the prev prefix sum can give k we count it and we here check that number by (prefixSum - k).
       unordered_map<int, int> prefixCount;
        prefixCount[0] = 1; // empty prefix (subarray starting from index 0)

        int prefixSum = 0;
        int cnt = 0;

        for (int x : nums) {
            prefixSum += x;

            if (prefixCount.find(prefixSum - k) != prefixCount.end()) {
                cnt += prefixCount[prefixSum - k];
            }

            prefixCount[prefixSum]++;
        }

        return cnt;
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/subarray-sum-equals-k/)