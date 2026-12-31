#include <vector>
#include <unordered_set>
using std::vector;
using std::unordered_set;

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_set<int> s;
        for (auto& e : edges) {
            if (s.count(e[0])) return e[0];
            if (s.count(e[1])) return e[1];
            s.insert(e[0]);
            s.insert(e[1]);
        }
        return -1;
    }
};
