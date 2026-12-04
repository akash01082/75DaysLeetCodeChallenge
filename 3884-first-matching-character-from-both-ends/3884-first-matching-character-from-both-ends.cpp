class Solution {
public:
    int firstMatchingIndex(string s) {
        int st=0,end=s.size()-1;
        while(st<=end){
            if(s[st]==s[end]) return st;
            else{
                st++;
                end--;
            }
        }
        return -1;
    }
};