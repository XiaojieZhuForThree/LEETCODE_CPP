#include <string>
#include <unordered_set>
using std::string;
using std::unordered_set;

class Solution {
public:
    int minimumBuckets(string A) {
        int ans = 0, n = size(A);
        unordered_set<int> s;
        for (int i = 0; i < n; i++) {
            if (A[i] == 'H' || i - 1 < 0 || i + 1 >= n) continue;
            if (A[i - 1] == 'H' && A[i + 1] == 'H' && !s.count(i - 1) && !s.count(i + 1)) {
                ans++;
                s.insert(i - 1);
                s.insert(i + 1);
            }
        }
        for (int i = 0; i < n; i++) {
            if (A[i] != 'H') continue;
            if (s.count(i)) continue;
            if (i - 1 < 0) {
                if (i + 1 >= n || A[i + 1] == 'H') return -1;
                else ans++;
            } else if (i + 1 >= n) {
                if (i - 1 < 0 || A[i - 1] == 'H') return -1;
                else ans++;
            } else {
                if (A[i - 1] == 'H' && A[i + 1] == 'H') return -1;
                else ans++;
            }
        }
        return ans;
    }
};
