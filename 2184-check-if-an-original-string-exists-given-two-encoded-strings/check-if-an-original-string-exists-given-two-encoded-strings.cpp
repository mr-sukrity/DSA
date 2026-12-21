class Solution {
public:
    static constexpr int OFFSET = 999;
    bool visited[41][41][1999] = {};

    bool possiblyEquals(string s1, string s2) {
        return match(s1, s2, 0, 0, 0);
    }

private:
    bool digit(char c) {
        return c >= '0' && c <= '9';
    }

    bool match(const string& s1, const string& s2,
               int i, int j, int difference) {
        if (i == s1.size() && j == s2.size()) {
            return difference == 0;
        }

        if (visited[i][j][difference + OFFSET]) {
            return false;
        }

        visited[i][j][difference + OFFSET] = true;

        if (difference <= 0 && i < s1.size() && digit(s1[i])) {
            int count = 0;
            for (int end = i; end < s1.size() && digit(s1[end]); end++) {
                count = count * 10 + s1[end] - '0';
                if (match(s1, s2, end + 1, j, difference + count)) {
                    return true;
                }
            }
        }

        if (difference >= 0 && j < s2.size() && digit(s2[j])) {
            int count = 0;
            for (int end = j; end < s2.size() && digit(s2[end]); end++) {
                count = count * 10 + s2[end] - '0';
                if (match(s1, s2, i, end + 1, difference - count)) {
                    return true;
                }
            }
        }

        if (difference < 0 && i < s1.size() && !digit(s1[i])) {
            return match(s1, s2, i + 1, j, difference + 1);
        }

        if (difference > 0 && j < s2.size() && !digit(s2[j])) {
            return match(s1, s2, i, j + 1, difference - 1);
        }

        return difference == 0
            && i < s1.size()
            && j < s2.size()
            && !digit(s1[i])
            && s1[i] == s2[j]
            && match(s1, s2, i + 1, j + 1, 0);
    }
};