#include <vector>
using std::vector;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> ans;
        int m = size(land), n = size(land[0]);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 0) continue;
                int k = i, l = j;
                while (k + 1 < m && land[k + 1][j] == 1) k++;
                while (l + 1 < n && land[i][l + 1] == 1) l++;
                ans.push_back({i, j, k, l});
                for (int s = i; s <= k; s++) {
                    for (int t = j; t <= l; t++) land[s][t] = 0;
                }
            }
        }
       return ans;
    }
};
