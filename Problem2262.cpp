#include <string>
#include <array>
#include <utility>
using std::string;
using std::array;
using std::exchange;

class Solution {
public:
    long long appealSum(string s) {
        array<int, 26> last;
        last.fill(-1);

        long long ans = 0;
        for (int i = 0; i < size(s); i++) {
            long long starts = i - exchange(last[s[i] - 'a'], i);
            long long ends = size(s) - i;
            ans += starts * ends;
        }
        return ans;
    }
};
