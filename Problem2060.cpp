#include <algorithm>
#include <cstddef>
#include <functional>
#include <string>
#include <unordered_set>

using std::hash;
using std::min;
using std::size_t;
using std::string;
using std::unordered_set;

class Solution {
    class Matcher {
        static constexpr int kMaxConsecutiveDigits = 3;

        struct State {
            int pos1;
            int pos2;
            int lengthDiff;

            bool operator==(const State&) const = default;
        };

        struct StateHash {
            size_t operator()(const State& state) const noexcept {
                size_t seed = hash<int>{}(state.pos1);
                combineHash(seed, hash<int>{}(state.pos2));
                combineHash(seed, hash<int>{}(state.lengthDiff));
                return seed;
            }
        };

        const string& first;
        const string& second;
        unordered_set<State, StateHash> failedStates;

    public:
        explicit Matcher(const string& first, const string& second)
            : first(first), second(second) {}

        bool canMatch() {
            return canMatchFrom(0, 0, 0);
        }

    private:
        bool canMatchFrom(int pos1, int pos2, int lengthDiff) {
            if (isAtEnd(first, pos1) && isAtEnd(second, pos2)) {
                return lengthDiff == 0;
            }

            const State state{pos1, pos2, lengthDiff};
            if (failedStates.contains(state)) {
                return false;
            }

            if (tryExpandFirst(pos1, pos2, lengthDiff) ||
                tryExpandSecond(pos1, pos2, lengthDiff) ||
                canAdvanceLetters(pos1, pos2, lengthDiff)) {
                return true;
            }

            failedStates.insert(state);
            return false;
        }

        bool tryExpandFirst(int pos1, int pos2, int lengthDiff) {
            return tryExpandDigits(first, pos1, [&](int nextPos1, int skip) {
                return canMatchFrom(nextPos1, pos2, lengthDiff + skip);
            });
        }

        bool tryExpandSecond(int pos1, int pos2, int lengthDiff) {
            return tryExpandDigits(second, pos2, [&](int nextPos2, int skip) {
                return canMatchFrom(pos1, nextPos2, lengthDiff - skip);
            });
        }

        template <typename TryNext>
        static bool tryExpandDigits(const string& encoded, int startPos, TryNext&& tryNext) {
            if (!hasDigitAt(encoded, startPos)) {
                return false;
            }

            int value = 0;
            int limit = min(startPos + kMaxConsecutiveDigits, static_cast<int>(encoded.size()));
            for (int endPos = startPos; endPos < limit && isDigit(encoded[endPos]); ++endPos) {
                value = value * 10 + (encoded[endPos] - '0');
                if (tryNext(endPos + 1, value)) {
                    return true;
                }
            }
            return false;
        }

        bool canAdvanceLetters(int pos1, int pos2, int lengthDiff) {
            if (lengthDiff > 0 && hasLetterAt(second, pos2)) {
                return canMatchFrom(pos1, pos2 + 1, lengthDiff - 1);
            }
            if (lengthDiff < 0 && hasLetterAt(first, pos1)) {
                return canMatchFrom(pos1 + 1, pos2, lengthDiff + 1);
            }
            if (lengthDiff == 0 && hasLetterAt(first, pos1) && hasLetterAt(second, pos2)) {
                return first[pos1] == second[pos2] && canMatchFrom(pos1 + 1, pos2 + 1, 0);
            }
            return false;
        }

        static bool isAtEnd(const string& encoded, int pos) {
            return pos == static_cast<int>(encoded.size());
        }

        static bool hasDigitAt(const string& encoded, int pos) {
            return pos < static_cast<int>(encoded.size()) && isDigit(encoded[pos]);
        }

        static bool hasLetterAt(const string& encoded, int pos) {
            return pos < static_cast<int>(encoded.size()) && isLowerLetter(encoded[pos]);
        }

        static bool isDigit(char c) {
            return c >= '0' && c <= '9';
        }

        static bool isLowerLetter(char c) {
            return c >= 'a' && c <= 'z';
        }

        static void combineHash(size_t& seed, size_t value) noexcept {
            constexpr size_t kGoldenRatioMix = 0x9e3779b9;
            seed ^= value + kGoldenRatioMix + (seed << 6) + (seed >> 2);
        }
    };

public:
    bool possiblyEquals(string s1, string s2) {
        Matcher matcher(s1, s2);
        return matcher.canMatch();
    }
};
