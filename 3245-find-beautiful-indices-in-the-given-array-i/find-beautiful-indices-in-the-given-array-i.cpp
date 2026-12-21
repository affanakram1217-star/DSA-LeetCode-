class Solution {
public:
    void computeLPS(string pattern, vector<int>& LPS){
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

    vector<int> KMP(string pattern, string txt){
        int N=txt.length();
        int M=pattern.length();

        vector<int> result;

        vector<int> LPS(M,0);
        computeLPS(pattern,LPS);

        int i=0;
        int j=0;

        while(i<N){
            if(txt[i]==pattern[j]){
                i++;
                j++;
            }
            if(j==M){
                result.push_back(i-j);
                j=LPS[j-1];
            }else if(i<N && pattern[j]!=txt[i]){
                if(j!=0){
                    j=LPS[j-1];
                }else{
                    i++;
                }
            }
        }

        return result;
    }

    vector<int> beautifulIndices(string s, string a, string b, int k) {
        int n=s.length();

        vector<int> i_indices=KMP(a,s);
        vector<int> j_indices=KMP(b,s);

        vector<int> result;

        for(int &i: i_indices){

            int left_limit=max(0,i-k);
            int right_limit=min(n,i+k);

            auto it=lower_bound(j_indices.begin(), j_indices.end(), left_limit);

            if(it!=j_indices.end() && *it<=right_limit){
                result.push_back(i);
            }
        }

        return result;
    }
};