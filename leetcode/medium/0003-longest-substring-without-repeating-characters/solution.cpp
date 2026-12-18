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