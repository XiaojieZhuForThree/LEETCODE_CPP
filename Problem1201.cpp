#include <algorithm>
#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = std::lcm(la, lb);
        long long bc = std::lcm(lb, lc);
        long long ac = std::lcm(la, lc);
        long long abc = std::lcm(ab, lc);

        long long low = std::min({la, lb, lc});
        long long high = 2000000000LL;

        while (low < high) {
            long long mid = low + ((high - low) >> 1);
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);

            if (count >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        return static_cast<int>(low);
    }
};
