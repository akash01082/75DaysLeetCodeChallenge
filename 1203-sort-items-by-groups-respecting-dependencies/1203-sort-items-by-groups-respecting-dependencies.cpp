class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Give every ungrouped item a unique group
        int totalGroups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // Step 2: Create two graphs
        vector<vector<int>> groupGraph(totalGroups);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(totalGroups, 0);
        vector<int> itemIndegree(n, 0);

        // Step 3: Build graphs using dependencies
        for (int i = 0; i < n; i++) {

            for (int j : beforeItems[i]) {

                int beforeGroup = group[j];
                int currentGroup = group[i];

                if (beforeGroup == currentGroup) {

                    // Same group: add item dependency
                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;

                } else {

                    // Different groups: add group dependency
                    groupGraph[beforeGroup].push_back(currentGroup);
                    groupIndegree[currentGroup]++;
                }
            }
        }

        // Step 4: Topological sort of groups
        queue<int> q;

        for (int i = 0; i < totalGroups; i++) {
            if (groupIndegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> groupOrder;

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            groupOrder.push_back(current);

            for (int next : groupGraph[current]) {
                groupIndegree[next]--;

                if (groupIndegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        // Cycle in group graph
        if (groupOrder.size() != totalGroups) {
            return {};
        }

        // Step 5: Topological sort of items
        // Process groups in their topological order
        vector<int> result;

        for (int g : groupOrder) {

            queue<int> itemQueue;
            int count = 0;

            // Add items of this group with indegree 0
            for (int i = 0; i < n; i++) {
                if (group[i] == g) {
                    count++;

                    if (itemIndegree[i] == 0) {
                        itemQueue.push(i);
                    }
                }
            }

            vector<int> items;

            while (!itemQueue.empty()) {
                int current = itemQueue.front();
                itemQueue.pop();

                items.push_back(current);

                for (int next : itemGraph[current]) {
                    itemIndegree[next]--;

                    if (itemIndegree[next] == 0) {
                        itemQueue.push(next);
                    }
                }
            }

            // Cycle among items of this group
            if (items.size() != count) {
                return {};
            }

            // Add this group's items together
            for (int item : items) {
                result.push_back(item);
            }
        }

        return result;
    }
};