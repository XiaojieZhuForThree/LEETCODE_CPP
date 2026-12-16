#include <vector>
#include <algorithm>
using std::vector;
using std::max;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = size(nums), ans = 1, cur = nums[0];
        vector<int> uc(n, 1), c(n, 1), ruc(n, 1), rc(n, 1);
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                uc[i] = 1 + uc[i - 1];
                if (nums[i] < cur) {
                    c[i] = uc[i];
                    cur = nums[i];
                }
                else c[i] = 1 + max(c[i - 1], uc[i - 1]);
            } else {
                uc[i] = 1;
                c[i] = 1 + uc[i - 1];
                cur = nums[i - 1];
            }
        }
        cur = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                ruc[i] = 1 + ruc[i + 1];
                if (nums[i] > cur) {
                    rc[i] = ruc[i];
                    cur = nums[i];
                }
                else rc[i] = 1 + max(ruc[i + 1], rc[i + 1]);
            } else {
                ruc[i] = 1;
                rc[i] = 1 + ruc[i + 1];
                cur = nums[i + 1];
            }
        }
        for (int i = 0; i < n; i++) ans = max(ans, max(max(uc[i], c[i]), max(ruc[i], rc[i])));
        return ans;
    }
};
