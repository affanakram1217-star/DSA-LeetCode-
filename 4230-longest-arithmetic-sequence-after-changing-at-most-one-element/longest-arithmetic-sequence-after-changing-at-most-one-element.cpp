class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n=nums.size();
        int result=3;
        //explore +1 cases
        int len=2;
        for(int i=2;i<n;i++){
            if(nums[i]-nums[i-1]==nums[i-1]-nums[i-2]){
                len++;
            }else{
                len=2;
            }
            result=max(result,min(len+1,n));
        }

        //merging case
        for(int i=1;i+1<n;i++){
            int gap=nums[i+1]-nums[i-1];
            if(gap%2!=0){ //agar odd hua to merge impossible h
                continue;
            }
            int d=gap/2;

            if(nums[i]==nums[i-1]+d){
                continue;
            }

            int left=1;
            for(int j=i-1;j>=1 && nums[j]-nums[j-1]==d;j--){
                left++;
            }

            int right=1;
            for(int j=i+1;j+1<n && nums[j+1]-nums[j]==d;j++){
                right++;
            }

            result=max(result,left+1+right);
        }

        return result;
    }
};