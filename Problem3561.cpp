#include <string>
#include <deque>
using std::string;
using std::deque;

class Solution {
public:
    string resultingString(string s) {
        deque<char> q;
        for (char c : s) {
            if (q.empty() || !yes(q.back(), c)) q.push_back(c);
            else q.pop_back();
        }
        string ans(begin(q), end(q));
        return ans;
    }
private:
    bool yes(char a, char b) {
        return abs(a - b) == 1 || abs(a - b) == 25;
    }
};
