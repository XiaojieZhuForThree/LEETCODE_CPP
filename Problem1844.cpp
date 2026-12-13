#include <string>
using std::string;

class Solution {
public:
    string replaceDigits(string s) {
        string ans = "";
        for (int i = 0; i < size(s); i++) {
            if (!isdigit(s[i])) ans += s[i];
            else ans += (s[i - 1] + (s[i] - '0'));
        }
        return ans;
    }
};
