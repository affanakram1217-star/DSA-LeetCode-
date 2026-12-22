class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26,0);

        for(char& ch: s){
            freq[ch-'a']++;
        }

        sort(freq.begin(),freq.end());

        return accumulate(freq.begin(),freq.end()-k,0);
    }
};