#include <vector>
#include <cstdlib>
using std::vector;
using std::abs;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long f = 0, s = 0;
        for (int i : nums) {
            if (abs(i) > f) {
                s = f;
                f = abs(i);
            } else if (abs(i) > s) s = abs(i);
        }
        return 1e5 * f * s;
    }
};
