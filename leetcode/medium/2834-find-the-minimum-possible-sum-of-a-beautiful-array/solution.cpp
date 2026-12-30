class Solution {
    static constexpr long long MOD = 1'000'000'007;

    static long long arithmeticSum(long long first, long long count) {
        if (count <= 0) return 0;
        long long total = count * (2 * first + count - 1) / 2;
        return total % MOD;
    }

public:
    long long minimumPossibleSum(int n, int target) {
        long long count = n;
        long long k = target / 2;

        long long lowCount = min(count, k);
        long long highCount = count - lowCount;

        return (arithmeticSum(1, lowCount) + arithmeticSum(target, highCount)) % MOD;
    }
};