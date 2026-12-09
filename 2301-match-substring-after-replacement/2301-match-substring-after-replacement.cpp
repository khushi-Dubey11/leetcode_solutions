class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {

        bool mp[128][128] = {};

        // Step 1: Store replacement mappings
        for (auto &v : mappings) {
            mp[v[0]][v[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Step 2: Check every possible window
        for (int i = 0; i <= n - m; i++) {

            bool valid = true;

            // Step 3: Compare characters
            for (int j = 0; j < m; j++) {

                char a = sub[j];
                char b = s[i + j];

                if (a != b && !mp[a][b]) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                return true;
            }
        }

        return false;
    }
};