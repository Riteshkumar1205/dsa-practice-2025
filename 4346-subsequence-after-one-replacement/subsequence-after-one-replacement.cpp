class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        
        if (n > m) return false;
        
        vector<int> pref(n, -1);
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                j++;
            }
            if (j < m) {
                pref[i] = j;
                j++;
            } else {
                break;
            }
        }
        
        if (pref[n - 1] != -1) return true;
        
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }
            if (j >= 0) {
                suff[i] = j;
                j--;
            } else {
                break;
            }
        }
        
        for (int i = 0; i < n; ++i) {
            int leftBound = (i == 0) ? -1 : pref[i - 1];
            int rightBound = (i == n - 1) ? m : suff[i + 1];
            
            if ((i == 0 || leftBound != -1) && 
                (i == n - 1 || rightBound != -1) && 
                (leftBound + 1 < rightBound)) {
                return true;
            }
        }
        
        return false;
    }
};