class Solution {
public:
    typedef long long ll;
    ll minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n=nums.size();

        vector<ll> prefixSum(n);
        vector<ll> prefixCostSum(n);

        vector<ll> dp(n+1);
        dp[n]=0;

        prefixSum[0]=nums[0];
        prefixCostSum[0]=cost[0];

        for(int i=1;i<n;i++){
            prefixSum[i]=prefixSum[i-1]+nums[i];
            prefixCostSum[i]=prefixCostSum[i-1]+cost[i];
        }

        for(int l=n-1;l>=0;l--){
            ll best=LLONG_MAX;
            ll costBeforeStart=(l>0)?prefixCostSum[l-1]:0;
            ll remainingCost=prefixCostSum[n-1]-costBeforeStart; //l se n-1 tak ka cost ka sum

            for(int r=l;r<n;r++){
                ll subarrCostSum=prefixCostSum[r]-costBeforeStart;
                ll currSubCost=(prefixSum[r]*subarrCostSum)+(k*remainingCost);

                best=min(best,currSubCost+dp[r+1]);
            }
            dp[l]=best;
        }

        return dp[0];

    }
};