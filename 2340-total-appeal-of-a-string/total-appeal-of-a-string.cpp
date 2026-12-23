class Solution {
public:
    typedef long long ll;
    long long appealSum(string s) {
        int n=s.length();
        ll result=0;
        vector<int> lastSeen(26,-1);

        for(int i=0;i<n;i++){
            int idx=s[i]-'a';
            int leftStart=i-lastSeen[idx];
            int rightEnd=n-i;

            result+=1LL*leftStart*rightEnd;

            lastSeen[idx]=i;
        }

        return result;
    }
};