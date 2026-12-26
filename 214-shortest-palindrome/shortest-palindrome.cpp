class Solution {
public:
    void computeLPS(string pattern, vector<int>&LPS){
        int M=pattern.length();
        int len=0;
        int i=1;

        LPS[0]=0;

        while(i<M){
            if(pattern[i]==pattern[len]){
                len++;
                LPS[i]=len;
                i++;
            }else{
                if(len!=0){
                    len=LPS[len-1];
                }else{
                    LPS[i]=0;
                    i++;
                }
            }
        }
    }
    string shortestPalindrome(string s) {
        string rev=s;
        reverse(rev.begin(),rev.end());

        string temp=s+"-"+rev;

        vector<int> LPS(temp.length(),0);
        computeLPS(temp,LPS);

        int longestLPSlength=LPS[temp.length()-1];

        string culprit=rev.substr(0,s.length()-longestLPSlength);

        return culprit+s;
    }
};