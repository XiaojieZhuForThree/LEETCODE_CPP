#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using std::vector;
using std::string;
using std::unordered_map;
using std::min;
using std::max;

struct UF {
    vector<int> par;
    UF(int n) {
        par.resize(n, 0);
        for (int i = 0; i < n; i++) par[i] = i;
    }
    void merge(int i, int j) {
        int pi = find(i), pj = find(j);
        if (pi == pj) return;
        par[pj] = pi;
    }
    int find(int i) {
        if (par[i] != i) par[i] = find(par[i]);
        return par[i];
    }
};
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = size(s);
        UF uf(n);
        for (auto& p : pairs) {
            int pi = min(p[0], p[1]), pj = max(p[0], p[1]);
            uf.merge(pi, pj);
        }
        unordered_map<int, vector<int>> m;
        for (int i = 0; i < n; i++) m[uf.find(i)].push_back(i);
        vector<char> v(n, '*');
        for (auto& p : m) {
            vector<char> t;
            for (int i : p.second) t.push_back(s[i]);
            sort(begin(p.second), end(p.second));
            sort(begin(t), end(t));
            for (int i = 0; i < size(p.second); i++) v[p.second[i]] = t[i];
        }
        string ans = "";
        for (char c : v) ans += c;
        return ans;
    }
};
