#include <vector>
#include <utility>
#include <algorithm>
using std::vector;
using std::pair;
using std::max;
using std::min;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<pair<int, int>> v;
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) v.push_back({max(0, i - lights[i]), min(n - 1, i + lights[i])});
        }
        sort(begin(v), end(v));
        int k = 0, reach = -1, count = 0;
        for (int p = 0; p < n; p++) {
            while (k < size(v) && v[k].first <= p) {
                reach = max(reach, v[k].second);
                k++;
            }
            if (reach < p) {
                count++;
                reach = p + 2;
            }
        }
        return count;
    }
};
