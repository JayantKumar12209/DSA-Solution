class Solution {
    static long long arithmeticSum(long long first, long long count) {
        if (count <= 0) return 0;
        return count * (2 * first + count - 1) / 2;
    }

public:
    long long minimumPossibleSum(int n, int target) {
        long long count = n;
        long long k = target / 2;

        long long lowCount = min(count, k);
        long long highCount = count - lowCount;

        return arithmeticSum(1, lowCount) + arithmeticSum(target, highCount);
    }
};