class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int n=bulbs.size();
        // sort(bulbs.begin(), bulbs.end());

        vector<int> ans;
        unordered_map<int,int> freq;

        for(int i=0;i<n;i++){
            freq[bulbs[i]]++;
        }

        for(auto it: freq){
            int bulb=it.first;
            int freqs=it.second;

            if(freqs%2!=0){
                ans.push_back(bulb);
            }
        }

        sort(ans.begin(),ans.end());

        return ans;
    }
};