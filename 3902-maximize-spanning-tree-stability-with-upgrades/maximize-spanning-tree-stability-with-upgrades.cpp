class DSU{
public:
    vector<int> par;
    vector<int> rank;

    DSU(int n){
        par.resize(n);
        rank.resize(n);

        for(int i=0;i<n;i++){
            par[i]=i;
        }
    }

    int find(int x){
        if(par[x]==x){
            return x;
        }
        return par[x]=find(par[x]);
    }

    bool Union(int a, int b){
        int parA=find(a);
        int parB=find(b);

        if(parA==parB){
            return false;
        }

        if(rank[parA]==rank[parB]){
            par[parB]=parA;
            rank[parA]++;
        }else if(rank[parA]>rank[parB]){
            par[parB]=parA;
        }else{
            par[parA]=parB;
        }

        return true;
    }
};

class Solution {
public:

    bool check(int n,vector<vector<int>>& edges,int k, int mid){
        DSU dsu(n);
        vector<vector<int>> upgradeCandidates;

        for(auto& edge: edges){
            int u=edge[0];
            int v=edge[1];
            int s=edge[2];
            int m=edge[3];

            if(m==1){
                if(s<mid){
                    return false;
                }
                dsu.Union(u,v);
            }else{
                if(s>=mid){
                    dsu.Union(u,v);
                }else if(2*s>=mid){
                    upgradeCandidates.push_back({u,v});
                }
            }
        }
        //checking the edges that can be upgraded should be added to mst 
        for(auto& edge: upgradeCandidates){
            int u=edge[0];
            int v=edge[1];

            if(dsu.find(u)!=dsu.find(v)){
                if(k<=0){
                    return false;
                }

                dsu.Union(u,v);
                k--;
            }
        }
        //ensuring that we get a spanning tree
        int root=dsu.find(0);
        for(int node=1;node<=n-1;node++){
            if(dsu.find(node)!=root){
                return false;
            }
        }

        return true;
    }

    int maxStability(int n, vector<vector<int>>& edges, int k) {
        DSU dsu(n);

        for(auto& edge: edges){
            int u=edge[0];
            int v=edge[1];
            int s=edge[2];
            int m=edge[3];

            if(m==1){
                if(dsu.find(u)==dsu.find(v)){
                    return -1;
                }
                dsu.Union(u,v);
            }
        }

        int l=1;
        int r=2*1e5;
        int result=-1;

        while(l<=r){
            int mid=l+(r-l)/2;

            if(check(n,edges,k,mid)){
                result=mid;
                l=mid+1;
            }else{
                r=mid-1;
            }
        }

        return result;
    }
};