class Solution {
public:
    vector<int> par;
    vector<int> rank;

    int find(int x){
        if(par[x]==x){
            return x;
        }
        return par[x]=find(par[x]);
    }

    void Union(int a, int b){
        int parA=find(a);
        int parB=find(b);

        if(parA==parB){
            return;
        }

        if(rank[parA]==rank[parB]){
            par[parB]=parA;
            rank[parA]++;
        }else if(rank[parA]>rank[parB]){
            par[parB]=parA;
        }else{
            par[parA]=parB;
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        par.resize(n);
        rank.assign(n,0);
       
        for(int i=0;i<n;i++){
            par[i]=i;
        }

        vector<bool> result;

        for(auto& req: requests){
            int u=req[0];
            int v=req[1];

            int rootU=find(u);
            int rootV=find(v);

            bool canBefriends=true;

            for(auto& res: restrictions){
                int x=res[0];
                int y=res[1];

                int rootX=find(x);
                int rootY=find(y);

                if((rootU==rootX && rootV==rootY)||(rootV==rootX && rootU==rootY)){
                    canBefriends=false;
                    break;
                }
            }
            if(canBefriends==true){
                Union(u,v);
            }
            result.push_back(canBefriends);
        }

        return result;
    }
};