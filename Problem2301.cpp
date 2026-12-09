#include <string>
#include <vector>
using std::string;
using std::vector;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool allowed[128][128] = {};

        for (auto& p : mappings) {
            allowed[p[0]][p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool match = true;

            for (int j = 0; j < m; j++) {
                if (sub[j] != s[i + j] &&
                    !allowed[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }
        return false;
    }
};
