class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> mp;
       
        for(int i=0;i<nums.size();i++){
            int key=nums[i];
            mp[key]=i;
        }
         for(int i=0;i<operations.size();i++){
            int key=operations[i][0];
            int val=operations[i][1];
            auto it=mp.find(key);
            mp[val]=move(it->second);
            nums[it->second]=val;
            mp.erase(it);
        }
        return nums;
    }
};