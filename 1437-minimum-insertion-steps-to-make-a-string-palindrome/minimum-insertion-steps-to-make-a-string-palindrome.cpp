class Solution {
public:
    int t[501][501];
    int solve(int i, int j, string& s){
        if(i>=j){
            return 0;
        }

        if(t[i][j]!=-1){
            return t[i][j];
        }

        int Steps=0;

        if(s[i]==s[j]){
            Steps=solve(i+1,j-1,s);
        }else{
            Steps=1+min(solve(i+1,j,s),solve(i,j-1,s));
        }

        return t[i][j]=Steps;

        
    }
    int minInsertions(string s) {
        int n=s.length();
        memset(t,-1,sizeof(t));
        return solve(0,n-1,s);
    }
};