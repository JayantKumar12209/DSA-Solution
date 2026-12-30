class Solution {
public:
    int countSuffix(vector<int>& nums, vector<int>& target) {
        int len = static_cast<int>(nums.size());
        if (len != static_cast<int>(target.size())) return 0;

        unordered_map<int, int> balance;
        balance.reserve(len * 2);
        for (int idx = 0; idx < len; ++idx) {
            ++balance[nums[idx]];
            --balance[target[idx]];
        }
        for (const auto& [val, delta] : balance) {
            if (delta != 0) return 0;
        }

        int mismatchPos = len - 1;
        for (int idx = 0; idx < len; ++idx) {
            if (nums[idx] != target[idx]) {
                mismatchPos = idx;
                break;
            }
        }

        int nonIncStart = 0;
        for (int idx = len - 1; idx > 0; --idx) {
            if (target[idx] > target[idx - 1]) {
                nonIncStart = idx;
                break;
            }
        }

        // Confirm candidates in [nonIncStart, mismatchPos] by exact suffix-sort check
        // for safety against duplicate-value edge cases.
        int validCount = 0;
        for (int start = nonIncStart; start <= mismatchPos; ++start) {
            bool prefixMatches = true;
            for (int k = 0; k < start; ++k) {
                if (nums[k] != target[k]) {
                    prefixMatches = false;
                    break;
                }
            }
            if (!prefixMatches) continue;

            vector<int> tail(nums.begin() + start, nums.end());
            sort(tail.begin(), tail.end(), greater<int>());
            bool suffixMatches = true;
            for (int k = start; k < len; ++k) {
                if (tail[k - start] != target[k]) {
                    suffixMatches = false;
                    break;
                }
            }
            if (suffixMatches) ++validCount;
        }

        return validCount;
    }
};