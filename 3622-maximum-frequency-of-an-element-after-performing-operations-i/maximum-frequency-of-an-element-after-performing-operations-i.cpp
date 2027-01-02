class Solution {
public:
    int maxFrequency(vector<int>& nums, int k, int numOperations) {
        int maxVal=*max_element(nums.begin(), nums.end())+k;
        vector<int> freq(maxVal+1,0);

        for(int& num: nums){
            freq[num]++;
        }

        //calculate cumSum;
        for(int i=1;i<=maxVal;i++){
            freq[i]+=freq[i-1];
        }

        int result=1;
        for(int target=0;target<=maxVal;target++){
            if(freq[target]==0){
                continue;
            }

            int L=max(0,target-k);
            int R=min(target+k,maxVal);

            int totalCount=freq[R]-(L>0?freq[L-1]:0);
            int targetCount=freq[target]-(target>0?freq[target-1]:0);

            int needConversion=totalCount-targetCount;
            int maxPossFreq=targetCount+min(needConversion,numOperations);

            result=max(result,maxPossFreq);
        }

        return result;
    }
};