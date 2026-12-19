class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n=s.length();
        int i=0;

        for(string& word: words){
            for(char& ch: word){
                if(i<n && s[i]==ch){
                    i++;
                }else{
                    return false;
                }
            }
            if(i==n){
                return true;
            }
        }

        return false;
    }
};