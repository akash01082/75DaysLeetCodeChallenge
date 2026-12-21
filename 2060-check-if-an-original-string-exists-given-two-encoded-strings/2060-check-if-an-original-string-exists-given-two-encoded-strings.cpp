class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        return dfs(s1, s2, 0, 0, 0);
    }

private:
    static const int OFFSET = 1000;      // shifts negative diff to a valid index
    bitset<2001> visited[41][41];        // states already explored

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n = s1.size(), m = s2.size();

        if (i == n && j == m) return diff == 0;

        // A state seen before must have failed, since success returns immediately
        if (visited[i][j][diff + OFFSET]) return false;
        visited[i][j][diff + OFFSET] = true;

        // Case 1: number in s1
        if (i < n && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + num)) return true;
            }
        }
        // Case 2: number in s2
        else if (j < m && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < m && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - num)) return true;
            }
        }
        // Case 3: s1 is ahead, so consume a letter of s2
        else if (diff > 0) {
            if (j < m) return dfs(s1, s2, i, j + 1, diff - 1);
        }
        // Case 4: s2 is ahead, so consume a letter of s1
        else if (diff < 0) {
            if (i < n) return dfs(s1, s2, i + 1, j, diff + 1);
        }
        // Case 5: both are letters, so they must match
        else {
            if (i < n && j < m && s1[i] == s2[j])
                return dfs(s1, s2, i + 1, j + 1, 0);
        }

        return false;
    }
};