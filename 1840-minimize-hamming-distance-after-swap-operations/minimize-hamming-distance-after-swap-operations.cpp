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

    int minimumHammingDistance(vector<int>& source, vector<int>& target, vector<vector<int>>& allowedSwaps) {
        int n=source.size();

        parent.resize(n);
        rank.assign(n,0);

        for(int i=0;i<n;i++){
            parent[i]=i;
        }

        unordered_map<int,unordered_map<int,int>> mp; //parent idx->element->frequency 

        for(auto& vec: allowedSwaps){
            Union(vec[0],vec[1]);
        }

        for(int i=0;i<n;i++){
            int currElement=source[i];
            int parent=find(i);

            mp[parent][currElement]++;
        }

        int hammingDist=0;

        for(int i=0;i<n;i++){
            int par=find(i);

            if(mp[par][target[i]]>0){
                mp[par][target[i]]--;
            }else{
                hammingDist++;
            }
        }

        return hammingDist;
    }
};