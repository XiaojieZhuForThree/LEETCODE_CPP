#include <algorithm>
#include <string>
#include <unordered_set>

using std::min;
using std::string;
using std::unordered_set;

class Solution {
    static constexpr int kMaxDigits = 3;

    static bool isDigit(char c) { return c >= '0' && c <= '9'; }
    static bool isLetter(char c) { return c >= 'a' && c <= 'z'; }

    static long long packState(int i, int j, int diff) {
        constexpr int kFieldBits = 20;
        constexpr int kDiffMask = (1 << kFieldBits) - 1;
        return (static_cast<long long>(i) << (2 * kFieldBits)) |
               (static_cast<long long>(j) << kFieldBits) |
               (diff & kDiffMask);
    }

    template <typename TryNext>
    static bool tryExpandDigits(const string& s, int pos, TryNext&& tryNext) {
        int n = static_cast<int>(s.size());
        int value = 0;
        for (int end = pos; end < min(pos + kMaxDigits, n) && isDigit(s[end]); ++end) {
            value = value * 10 + (s[end] - '0');
            if (tryNext(end + 1, value)) return true;
        }
        return false;
    }

    static bool canMatch(const string& s1, const string& s2, int i, int j, int diff,
                         unordered_set<long long>& failed) {
        int m = static_cast<int>(s1.size()), n = static_cast<int>(s2.size());
        if (i == m && j == n) return diff == 0;

        long long key = packState(i, j, diff);
        if (failed.contains(key)) return false;

        if (tryExpandDigits(s1, i, [&](int next, int skip) {
                return canMatch(s1, s2, next, j, diff + skip, failed);
            }) ||
            tryExpandDigits(s2, j, [&](int next, int skip) {
                return canMatch(s1, s2, i, next, diff - skip, failed);
            })) {
            return true;
        }

        bool matched = false;
        if (diff > 0 && j < n && isLetter(s2[j])) {
            matched = canMatch(s1, s2, i, j + 1, diff - 1, failed);
        } else if (diff < 0 && i < m && isLetter(s1[i])) {
            matched = canMatch(s1, s2, i + 1, j, diff + 1, failed);
        } else if (diff == 0 && i < m && j < n &&
                   isLetter(s1[i]) && isLetter(s2[j]) && s1[i] == s2[j]) {
            matched = canMatch(s1, s2, i + 1, j + 1, 0, failed);
        }

        if (!matched) failed.insert(key);
        return matched;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        unordered_set<long long> failed;
        return canMatch(s1, s2, 0, 0, 0, failed);
    }
};
