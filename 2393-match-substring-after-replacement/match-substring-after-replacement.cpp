class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int m = sub.size();
        int words = (m + 63) / 64;
        vector<vector<unsigned long long>> base(128, vector<unsigned long long>(words, 0));

        for (int j = 0; j < m; j++) {
            base[sub[j]][j / 64] |= 1ULL << (j % 64);
        }
        auto mask = base;
        for (auto& pair : mappings) {
            for (int w = 0; w < words; w++) {
                mask[pair[1]][w] |= base[pair[0]][w];
            }
        }

        vector<unsigned long long> state(words, 0);
        for (char c : s) {
            unsigned long long carry = 1;
            for (int w = 0; w < words; w++) {
                unsigned long long nextCarry = state[w] >> 63;
                state[w] = ((state[w] << 1) | carry) & mask[c][w];
                carry = nextCarry;
            }
            if ((state[(m - 1) / 64] >> ((m - 1) % 64)) & 1ULL) {
                return true;
            }
        }
        return false;
    }
};