#include <string>
using std::string;

class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = size(s);
        for (int i = 0; i * 2 < n; i++) {
            if (s[i] == s[n - 1 - i]) return i;
        }
        return -1;
    }
};
