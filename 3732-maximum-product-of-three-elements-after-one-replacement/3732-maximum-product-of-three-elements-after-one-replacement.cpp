class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n=nums.size();
        long long large=nums[0],slarge=INT_MIN;
        
        for(int i=1;i<n;i++){
            if(abs(nums[i]) > abs(large)){
                slarge=large;
                large=nums[i];
            }else if ( slarge==INT_MIN ) slarge=nums[i]; 
            else if( abs(nums[i]) >  abs(slarge) ){
                    slarge=nums[i];
            }
        }
        long long  res=abs(slarge)*abs(large)*100000;
        return res;
    }
};