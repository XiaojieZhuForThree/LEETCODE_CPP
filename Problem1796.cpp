#include <string>
using std::string;

class Solution {
public:
    int secondHighest(string s) {
        int a = -1, b = -1;
        for (char c : s) {
            if (!isdigit(c)) continue;
            int cur = c - '0';
            if (cur > a) {
                b = a;
                a = cur;
            } else if (cur < a && cur > b) b = cur;
        }
        return b;
    }
};
