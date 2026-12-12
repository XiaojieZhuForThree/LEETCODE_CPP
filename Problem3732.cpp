#include <vector>
#include <cstdlib>
using std::vector;
using std::abs;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;
        for (int x : nums) {
            long long a = abs(static_cast<long long>(x));
            if (a >= first) {
                second = first;
                first = a;
            } else if (a > second) {
                second = a;
            }
        }
        return 100000LL * first * second;
    }
};
