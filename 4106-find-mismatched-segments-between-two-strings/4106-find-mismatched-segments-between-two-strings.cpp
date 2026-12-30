  class Solution {
public:
    vector<vector<string>> findMismatchedSegments(string s1, string s2) {
        vector<vector<string>> segments;
        int n = static_cast<int>(s1.size());
        int idx = 0;

        while (idx < n) {
            if (s1[idx] == s2[idx]) {
                ++idx;
                continue;
            }

            int start = idx;
            while (idx < n && s1[idx] != s2[idx]) {
                ++idx;
            }

            int len = idx - start;
            segments.push_back({s1.substr(start, len), s2.substr(start, len)});
        }

        return segments;
    }
};