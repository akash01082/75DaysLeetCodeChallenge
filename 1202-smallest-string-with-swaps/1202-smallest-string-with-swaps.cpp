class Solution {
public:
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB)
            return;

        if (size[rootA] < size[rootB])
            swap(rootA, rootB);

        parent[rootB] = rootA;
        size[rootA] += size[rootB];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();

        parent.resize(n);
        size.assign(n, 1);

        // Initialize parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Connect the given pairs
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Store indices of each connected component
        vector<vector<int>> groups(n);

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Sort characters in each component
        for (int i = 0; i < n; i++) {
            if (groups[i].empty())
                continue;

            string chars = "";

            for (int index : groups[i]) {
                chars += s[index];
            }

            sort(chars.begin(), chars.end());

            // Place sorted characters at sorted indices
            for (int j = 0; j < groups[i].size(); j++) {
                s[groups[i][j]] = chars[j];
            }
        }

        return s;
    }
};