#include <vector>
using std::vector;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int ans = 0, cur = INT_MAX, n = size(nums);
        vector<long long> p(begin(nums), end(nums));
        for (int i = 1; i < n; i++) p[i] += p[i - 1];
        for (int i = 0; i < n; i++) {
            long long val1 = p[i], val2 = p[n - 1] - p[i];
            long long a1 = val1 / (i + 1), a2 = i == n - 1 ? 0 : (val2 / (n - i - 1));
            if (abs(a1 - a2) < cur) {
                cur = abs(a1 - a2);
                ans = i;
            }
        }
        return ans;
    }
};
