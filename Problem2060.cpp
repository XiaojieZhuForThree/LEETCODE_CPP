#include <algorithm>
#include <string>
#include <unordered_set>

using std::min, std::string, std::unordered_set;

class Solution {
    static constexpr int kMaxDigits = 3;
    static bool isDigit(char c) { return c >= '0' && c <= '9'; }
    static bool isLetter(char c) { return c >= 'a' && c <= 'z'; }

    static long long pack(int i, int j, int diff) {
        return ((long long)i << 40) | ((long long)j << 20) | (diff & 0xFFFFF);
    }

    static bool expandDigits(const string& s, int pos, auto&& tryNext) {
        int n = s.size(), val = 0;
        for (int end = pos; end < min(pos + kMaxDigits, n) && isDigit(s[end]); ++end) {
            val = val * 10 + (s[end] - '0');
            if (tryNext(end + 1, val)) return true;
        }
        return false;
    }

    static bool canMatch(const string& s1, const string& s2, int i, int j, int diff,
                         unordered_set<long long>& failed) {
        int m = s1.size(), n = s2.size();
        if (i == m && j == n) return diff == 0;

        long long key = pack(i, j, diff);
        if (failed.contains(key)) return false;

        auto go = [&](int ni, int nj, int nd) {
            return canMatch(s1, s2, ni, nj, nd, failed);
        };
        if (expandDigits(s1, i, [&](int next, int k) { return go(next, j, diff + k); }) ||
            expandDigits(s2, j, [&](int next, int k) { return go(i, next, diff - k); }))
            return true;

        bool ok = false;
        if (diff > 0 && j < n && isLetter(s2[j])) ok = go(i, j + 1, diff - 1);
        else if (diff < 0 && i < m && isLetter(s1[i])) ok = go(i + 1, j, diff + 1);
        else if (diff == 0 && i < m && j < n && s1[i] == s2[j] && isLetter(s1[i]))
            ok = go(i + 1, j + 1, 0);

        if (!ok) failed.insert(key);
        return ok;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        unordered_set<long long> failed;
        return canMatch(s1, s2, 0, 0, 0, failed);
    }
};
