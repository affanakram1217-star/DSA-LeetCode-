class Solution {
public:
    int t[41][41][1999];
    bool solve(int i, int j, int diff, string&s1, string& s2){
        //Base Case
        if(i==s1.length() && j==s2.length()){
            return diff==0;
        }

        if(t[i][j][diff+999]!=-1){
            return t[i][j][diff+999];
        }

        //case 1 digit in s1
        if(i<s1.size() && isdigit(s1[i])){
            int num=0;

            for(int k=i;k<s1.size() && k<i+3 && isdigit(s1[k]);k++){
                num=(num*10)+(s1[k]-'0');
                if(solve(k+1,j,diff+num,s1,s2)){
                    return t[i][j][diff+999]=true;
                }
            }
        }

        //case 2 digit in s2
        if(j<s2.size() && isdigit(s2[j])){
            int num=0;

            for(int k=j;k<s2.size() && k<j+3 && isdigit(s2[k]);k++){
                num=(num*10)+(s2[k]-'0');
                if(solve(i,k+1,diff-num,s1,s2)){
                    return t[i][j][diff+999]=true;
                }
            }
        }

        //case 3 
        if(j<s2.size() && diff>0 && isalpha(s2[j])){
            if(solve(i,j+1,diff-1,s1,s2)){
                return t[i][j][diff+999]=true;
            }
        }

        //case 4
        if(i<s1.size() && diff<0 && isalpha(s1[i])){
            if(solve(i+1,j,diff+1,s1,s2)){
                return t[i][j][diff+999]=true;
            }
        }

        //case 5
        if(diff==0 && i<s1.size() && j<s2.size() && s1[i]==s2[j]){
            if(solve(i+1,j+1,diff,s1,s2)){
                return t[i][j][diff+999]=true;
            }
        }

        return t[i][j][diff+999]=false;
    }
    bool possiblyEquals(string s1, string s2) {
        memset(t,-1,sizeof(t));
        return solve(0,0,0,s1,s2);
    }
};