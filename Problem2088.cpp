#include <vector>
#include <algorithm>
using std::vector;
using std::min;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = count(grid);
        reverse(begin(grid), end(grid));  
        ans += count(grid);
        return ans;
    }
private:
    int count(vector<vector<int>> grid){
        int i, j, n = size(grid), m = size(grid[0]), ans = 0;
        for(i = 1; i < n; i++){
            for(j = 1; j < m - 1; j++){
                if(grid[i][j] && grid[i - 1][j]){
                    grid[i][j] = min(grid[i - 1][j - 1], grid[i - 1][j + 1]) + 1;
                    ans += grid[i][j] - 1;
                }
            }
        }
        return ans;
    }
};
