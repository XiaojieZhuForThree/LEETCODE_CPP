#include <string>
#include <vector>
#include <algorithm>
using std::string;
using std::vector;


class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> v(26, 0);
        for (char c : s) v[c - 'a']++;
        sort(begin(v), end(v));
        int i = 0, ans = 0;
        while (i < size(v) && v[i] == 0) i++;
        while (i < size(v) && size(v) - i > k) ans += v[i++];
        return ans;
    }
};
