class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int maxEl=INT_MIN;
        int SecondMaxEl=INT_MIN;

        int n=nums.size();

        for(int i=0;i<n;i++){
            if(abs(nums[i])>maxEl){
                SecondMaxEl=maxEl;
                maxEl=abs(nums[i]);
            }else if(abs(nums[i])>SecondMaxEl){
                SecondMaxEl=abs(nums[i]);
            }
        }

        return 1LL*maxEl*SecondMaxEl*1e5;
    }
};