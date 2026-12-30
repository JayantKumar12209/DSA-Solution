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

        // First index where nums and target differ (prefix must stay untouched)
        int mismatchPos = len - 1;
        for (int idx = 0; idx < len; ++idx) {
            if (nums[idx] != target[idx]) {
                mismatchPos = idx;
                break;
            }
        }

        // Earliest index from which target is non-increasing till the end
        int nonIncStart = 0;
        for (int idx = len - 1; idx > 0; --idx) {
            if (target[idx] > target[idx - 1]) {
                nonIncStart = idx;
                break;
            }
        }

        if (nonIncStart > mismatchPos) return 0;
        return mismatchPos - nonIncStart + 1;
    }
};