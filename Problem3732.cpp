#include <vector>
#include <algorithm>
using std::vector;
using std::max;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        vector<int> n, nn;
        for(int i : nums) {
            if (i < 0) n.push_back(i);
            else nn.push_back(i);
        }
        sort(begin(n), end(n));
        sort(begin(nn), end(nn));
        if (n.empty()) return 1e5 * nn[size(nn) - 1] * nn[size(nn) - 2];
        if (size(n) == 1) {
            long long val1 = 1e5 * nn[size(nn) - 1] * nn[size(nn) - 2], val2 = -1e5 * n[0] * nn[size(nn) - 1];
            return max(val1, val2);
        }
        if (size(n) == 2) {
            if (size(nn) == 1) {
                long long val1 = 1e5 * n[0] * n[1], val2 = -1e5 * n[0] * nn[0];
                return max(val1, val2);
            } else {
                long long val1 = 1e5 * n[0] * n[1], val2 = 1e5 * nn[size(nn) - 1] * nn[size(nn) - 2], val3 = -1e5 * n[0] * nn[size(nn) - 1];
                return max(val1, max(val2, val3));
            }
        } else {
            if (size(nn) == 0) return 1e5 * n[0] * n[1];
            else if (size(nn) == 1) {
                long long val1 = 1e5 * n[0] * n[1], val2 = -1e5 * n[0] * nn[0];
                return max(val1, val2);
            } else {
                long long val1 = 1e5 * n[0] * n[1], val2 = 1e5 * nn[size(nn) - 1] * nn[size(nn) - 2], val3 = -1e5 * n[0] * nn[size(nn) - 1];
                return max(val1, max(val2, val3));
            }
        }
    }
};
