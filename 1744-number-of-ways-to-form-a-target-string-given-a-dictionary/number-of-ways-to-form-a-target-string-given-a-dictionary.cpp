class Solution {
public:
    int M=1e9+7;
    int numWays(vector<string>& words, string target) {
        int m=target.length();
        int k=words[0].length();

        vector<vector<long long>> freq(26,vector<long long>(k));
        for(int col=0;col<k;col++){
            for(string& word: words){
                char ch=word[col];
                freq[ch-'a'][col]++;
            }
        }

        vector<vector<long long>> t(m+1,vector<long long>(k+1,0));
        t[0][0]=1;

        for(int i=0;i<=m;i++){
            for(int j=0;j<=k;j++){
                if(j+1<=k){
                    t[i][j+1]=(t[i][j+1]+t[i][j])%M;
                }

                if(j+1<=k && i+1<=m){
                    t[i+1][j+1]=(t[i+1][j+1]+t[i][j]*freq[target[i]-'a'][j])%M;
                }
            }
        }

        return t[m][k];
    }
};