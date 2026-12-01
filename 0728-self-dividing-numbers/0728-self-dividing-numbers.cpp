class Solution {
public:
    bool selfDiv(int n){
        int num=n;
        while(num>0){
            int dig=num%10;
            if(dig==0) return false;
            if(n%dig!=0) return false;
            num/=10;
        }
        return true;
    }
    vector<int> selfDividingNumbers(int left, int right) {
        vector<int> res;
        for(int i=left;i<=right;i++){
            if(selfDiv(i)) res.push_back(i); 
        }
        return res;
    }
};