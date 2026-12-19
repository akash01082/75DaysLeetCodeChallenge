
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = s.size();
        string og = "";

        for(int i = 0; i < words.size(); i++) {
            og += words[i];

            if(og == s) return true;

            if(og.size() >= n) return false;
        }

        return false;
    }
};
