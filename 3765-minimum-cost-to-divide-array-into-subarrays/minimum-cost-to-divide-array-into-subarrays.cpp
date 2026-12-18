class Solution {
public:
    typedef long long ll;
    int n;
    ll t[1001];
    ll solve(int l, int k, vector<ll> &prefixSum,vector<ll> &prefixCostSum){
        if(l==n){
            return 0;
        }

        if(t[l]!=-1){
            return t[l];
        }
        ll best=LLONG_MAX;
        ll costBeforeStart=(l>0)?prefixCostSum[l-1]:0;
        ll remainingCost=prefixCostSum[n-1]-costBeforeStart; //l se n-1 tak ka cost ka sum

        for(int r=l;r<n;r++){
            ll SubarrCostSum=prefixCostSum[r]-costBeforeStart;

            ll currSubarrCost=(prefixSum[r]*SubarrCostSum)+(k*remainingCost);
            best=min(best,currSubarrCost+solve(r+1,k,prefixSum,prefixCostSum));
        }

        return t[l]=best;
    }

    ll minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n=nums.size();

        vector<ll> prefixSum(n);
        vector<ll> prefixCostSum(n);

        prefixSum[0]=nums[0];
        prefixCostSum[0]=cost[0];

        for(int i=1;i<n;i++){
            prefixSum[i]=prefixSum[i-1]+nums[i];
            prefixCostSum[i]=prefixCostSum[i-1]+cost[i];
        }

        memset(t,-1,sizeof(t));
        return solve(0,k,prefixSum,prefixCostSum);
    }
};