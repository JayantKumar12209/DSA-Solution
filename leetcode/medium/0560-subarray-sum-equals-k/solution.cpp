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