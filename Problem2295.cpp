#include <vector>
#include <unordered_map>
using std::vector;
using std::unordered_map;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> ps;
        for (int i = 0; i < size(nums); i++) ps[nums[i]] = i;
        for (auto& o : operations) {
            int i = ps[o[0]];
            nums[i] = o[1];
            ps[o[1]] = i;
        }
        return nums;
    }
};
