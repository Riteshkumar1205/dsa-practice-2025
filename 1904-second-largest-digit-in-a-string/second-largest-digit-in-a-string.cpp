class Solution {
public:
    int secondHighest(string s) {
        bool seen[10] = {false};

        for (char c : s) {
            if (isdigit(c)) {
                seen[c - '0'] = true;
            }
        }

        int count = 0;
        for (int d = 9; d >= 0; d--) {
            if (seen[d]) {
                count++;
                if (count == 2) return d;
            }
        }

        return -1;
    }
};