class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int m=s.length();
        int n=sub.length();

        unordered_map<char,unordered_set<char>> mp;
        for(auto& map: mappings){
            int from=map[0];
            int to=map[1];

            mp[from].insert(to);
        }

        for(int i=0;i<=m-n;i++){
            bool found=true;

            for(int j=0;j<n;j++){
                char c1=s[i+j];
                char c2=sub[j];

                if(c1!=c2 && !mp[c2].count(c1)){
                    found=false;
                    break;
                }
            }
            if(found==true){
                return true;
            }
        }

        return false;
    }
};