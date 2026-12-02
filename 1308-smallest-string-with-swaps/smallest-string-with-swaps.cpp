class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    int find(int x){
        if(parent[x]==x){
            return x;
        }
        return parent[x]=find(parent[x]);
    }

    void Union(int a, int b){
        int parA=find(a);
        int parB=find(b);

        if(parA==parB){
            return;
        }

        if(rank[parA]==rank[parB]){
            parent[parB]=parA;
            rank[parA]++;
        }else if(rank[parA]>rank[parB]){
            parent[parB]=parA;
        }else{
            parent[parA]=parB;
        }
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n=s.length();

        parent.resize(n);
        rank.assign(n,0);

        for(int i=0;i<n;i++){
            parent[i]=i;
        }

        for(auto& p:pairs){
            Union(p[0],p[1]);
        }

        unordered_map<int,vector<int>> mp; //parent:child indices
        for(int i=0;i<n;i++){
            int root=find(i);
            mp[root].push_back(i);
        }

        for(auto& [root,indices]:mp){
            string chars;
            for(auto& idx: indices){
                chars+=s[idx];
            }

            sort(chars.begin(),chars.end());

            for(int k=0;k<indices.size();k++){
                int idx=indices[k];
                s[idx]=chars[k];
            }
        }

        return s;

    }
};