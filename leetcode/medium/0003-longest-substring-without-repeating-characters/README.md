# Longest Substring Without Repeating Characters

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given a string `s`, find the length of the **longest** **substring** without duplicate characters.

 

Original
C++
 **Example 1:** 

```
Input: s = "abcabcbb"
Output: 3
Explanation: The answer is "abc", with the length of 3. Note that "bca" and "cab" are also correct answers.

```

 **Example 2:** 

```
Input: s = "bbbbb"
Output: 1
Explanation: The answer is "b", with the length of 1.

```

 **Example 3:** 

```
Input: s = "pwwkew"
Output: 3
Explanation: The answer is "wke", with the length of 3.
Notice that the answer must be a substring, "pwke" is a subsequence and not a substring.

```

 

 **Constraints:** 

- `0 <= s.length <= 105`
- `s` consists of English letters, digits, symbols and spaces.

## Solution

**Language:** C++  
**Runtime:** 14 ms (beats 73.12%)  
**Memory:** 19.1 MB (beats 74.18%)  
**Submitted:** 2026-12-18T16:56:29.558Z  

```cpp
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        //variable sliding window
        int n = s.size();
        vector<int>freq(256,0);
        int left =0, cnt = 0;
        for(int right = 0; right < n; right++){
           
            freq[s[right]]++;
           // count++;
            
           while(freq[s[right]] > 1){
                freq[s[left]]--;
                left++;
               // count--;
            }  cnt  = max(cnt, right-left+1);
        }return cnt;
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/longest-substring-without-repeating-characters/)