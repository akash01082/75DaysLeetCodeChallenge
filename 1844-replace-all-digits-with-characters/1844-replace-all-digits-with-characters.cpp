class Solution {
public:
    string replaceDigits(string s) {
        for(int i=1;i<s.size();i+=2){
            char ch=s[i-1];
            int gap=s[i]-'0';
            char newChar= ch + gap;
            s[i]=newChar;
        }
        return s;
    }
};