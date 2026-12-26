#include <vector>
#include <unordered_map>
using std::vector;
using std::unordered_map;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        unordered_map<int, bool> m;
        for (int i : bulbs) {
            if (m.count(i)) m[i] = !m[i];
            else m[i] = true;
        }
        vector<int> ans;
        for (int i = 1; i <= 100; i++) {
            if (m.count(i) && m[i]) ans.push_back(i);
        }
        return ans;
    }
};
