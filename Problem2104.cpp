#include <vector>
using std::vector;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long ans = 0;
        for (int i = 0; i < size(nums); i++) {
            int l = nums[i], h = nums[i];
            for (int j = i; j < size(nums); j++) {
                l = std::min(l, nums[j]);
                h = std::max(h, nums[j]);
                ans += h - l;
            }
        }
        return ans;
    }
};
