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