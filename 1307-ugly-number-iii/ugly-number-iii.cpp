class Solution {
public:
    typedef long long ll;
    ll ab,ac,bc,abc;

    ll countUglyNum(ll n, ll a, ll b, ll c){
        ll count=n/a+n/b+n/c;

        count-=n/ab;
        count-=n/ac;
        count-=n/bc;

        count+=n/abc;

        return count;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        ab=lcm(1LL*a,1LL*b);
        ac=lcm(1LL*a,1LL*c);
        bc=lcm(1LL*b,1LL*c);
        abc=lcm(1LL*ab,1LL*c);

        ll l=0;
        ll r=2e9;

        ll result=2e9;

        while(l<=r){
            ll mid=l+(r-l)/2;
            if(countUglyNum(mid,a,b,c)>=n){
                result=mid;
                r=mid-1;
            }else{
                l=mid+1;
            }
        }

        return result;
    }
};