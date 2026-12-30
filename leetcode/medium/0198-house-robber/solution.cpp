class Solution {
public:
    int rob(vector<int>& nums) {
        int prevSkip = 0; // max money if we skip the previous house
        int prevTake = 0; // max money if we robbed the previous house

        for (int amount : nums) {
            int curSkip = max(prevSkip, prevTake);
            int curTake = prevSkip + amount;

            prevSkip = curSkip;
            prevTake = curTake;
        }

        return max(prevSkip, prevTake);
    }
};