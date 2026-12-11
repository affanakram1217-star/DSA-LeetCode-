class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n=s.length();
        int m=t.length();

        vector<int> leftFirstFreeIdx(n,100001);
        int j=0; //iterates over the string t
        for(int i=0;i<n;i++){
            while(j<m && t[j]!=s[i]){
                j++;
            }
            if(j==m){
                break;
            }
            leftFirstFreeIdx[i]=j+1;
            j++;
        }

        vector<int> rightFirstFreeIdx(n,-1);
        j=m-1;
        for(int i=n-1;i>=0;i--){
            while(j>=0 && t[j]!=s[i]){
                j--;
            }
            if(j<0){
                break;
            }
            rightFirstFreeIdx[i]=j-1;
            j--;
        }

        for(int i=0;i<n;i++){
            int leftFree=(i-1>=0)?leftFirstFreeIdx[i-1]:0;
            int rightfree=(i+1<n)?rightFirstFreeIdx[i+1]:m-1;

            if(leftFree<=rightfree){
                return true;
            }
        }
        return false;

    }
};