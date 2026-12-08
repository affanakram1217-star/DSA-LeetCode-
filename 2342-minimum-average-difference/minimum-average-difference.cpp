class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n=nums.size();

        long long LS=0;
        long long RS=0;

        long long sum=0;
        for(int i=0;i<n;i++){
            sum+=nums[i];
        }

        int result=INT_MAX;
        int idx=-1;

        for(int i=0;i<n;i++){
            LS+=nums[i];
            RS=sum-LS;

            int n1=i+1;
            int n2=n-n1;

            long long leftAvg=LS/n1;
            long long rightAvg=(i==n-1)?0:RS/n2;
            int diff=abs(leftAvg-rightAvg);

            if(result>diff){
                result=diff;
                idx=i;
            }
        }

        return idx;
    }
};