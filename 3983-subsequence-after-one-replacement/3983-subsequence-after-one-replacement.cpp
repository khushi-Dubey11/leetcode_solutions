class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size();
        int n = t.size();

        if (m > n) return false;

        // left[i] = earliest position in t where
        // s[0...i] can be matched
        vector<int> left(m, -1);

        int j = 0;

        for (int i = 0; i < m; i++) {
            while (j < n && s[i] != t[j]) {
                j++;
            }

            if (j == n) break;

            left[i] = j;
            j++;
        }

        // Already a subsequence
        if (left[m - 1] != -1) {
            return true;
        }

        // right[i] = latest position in t where
        // s[i...m-1] can be matched
        vector<int> right(m, -1);

        j = n - 1;

        for (int i = m - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j < 0) break;

            right[i] = j;
            j--;
        }

        // Try replacing each character of s
        for (int i = 0; i < m; i++) {

            int L = (i == 0) ? -1 : left[i - 1];
            int R = (i == m - 1) ? n : right[i + 1];

            if (L != -1 || i == 0) {
                if (R != -1 || i == m - 1) {
                    if (R - L > 1) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
};