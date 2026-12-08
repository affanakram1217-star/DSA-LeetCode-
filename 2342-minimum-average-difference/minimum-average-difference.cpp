class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n=nums.size();

        vector<long long> prefixSum(n);
        vector<long long> suffixSum(n);

        int ans=0;
        int result=INT_MAX;

        prefixSum[0]=nums[0];
        for(int i=1;i<n;i++){
            prefixSum[i]=nums[i]+prefixSum[i-1];
        }

        suffixSum[n-1]=nums[n-1];
        for(int i=n-2;i>=0;i--){
            suffixSum[i]=suffixSum[i+1]+nums[i];
        }

        for(int i=0;i<n;i++){
            long long leftAvg=prefixSum[i]/(i+1);
            long long rightAvg=(i==n-1)?0:suffixSum[i+1]/(n-i-1);

            int diff=abs(leftAvg-rightAvg);
            if(result>diff){
                result=diff;
                ans=i;
            }
        }

        return ans;
    }
};