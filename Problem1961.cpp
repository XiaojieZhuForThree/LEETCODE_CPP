#include <string>
#include <vector>
using std::string;
using std::vector;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string base = "";
        for (string& w : words) {
            if (base + w == s) return true;
            base += w;
        }
        return false;
    }
};
