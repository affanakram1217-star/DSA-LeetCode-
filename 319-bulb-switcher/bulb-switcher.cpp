class Solution {
public:
    typedef long long ll;
    int bulbSwitch(int n) {
        if(n<=1){
            return n;
        }

        ll low=1;
        ll high=n;
        ll ans=0;

        while(low<=high){
            ll mid=low+(high-low)/2;
            if(mid*mid<=n){
                ans=mid;
                low=mid+1;
            }else{
                high=mid-1;
            }
        }

        return ans;
        
    }
};