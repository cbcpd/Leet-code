
class Solution {
public:
    int firstMatchingIndex(string s) {
        int sz = s.size();
        int mid = sz / 2;
        for (int pos = 0; pos <= mid; ++pos) {
            if (s[pos] == s[sz - 1 - pos]) {
                return pos;
            }
        }
        return -1;
    }
};