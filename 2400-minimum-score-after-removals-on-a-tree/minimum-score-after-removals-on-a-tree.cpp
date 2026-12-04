class Solution {
public:
    void dfs(int node,int parent,vector<int>& subtreeXor, vector<int>& inTime, vector<int>& outTime,int &timer,unordered_map<int,vector<int>> &adj,vector<int>& nums){
        subtreeXor[node]=nums[node];
        inTime[node]=timer;
        timer++;

        for(int& ngbr: adj[node]){
            if(ngbr!=parent){
                dfs(ngbr,node,subtreeXor,inTime,outTime,timer,adj,nums);
                subtreeXor[node]^=subtreeXor[ngbr];
            }
        }

        outTime[node]=timer;
        timer++;
    }

    bool isAncestor(int u, int v, vector<int>& inTime, vector<int>& outTime){
        return ((inTime[v]>=inTime[u]) && (outTime[u]>=outTime[v]));
    }

    int getScore(int a, int b, int c){
        int maxScore=max({a,b,c});
        int minScore=min({a,b,c});

        return maxScore-minScore;
    }

    int minimumScore(vector<int>& nums, vector<vector<int>>& edges) {
        int n=nums.size();

        unordered_map<int,vector<int>> adj;
        for(auto& edge: edges){
            int u=edge[0];
            int v=edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> subtreeXor(n,0);
        vector<int> inTime(n);
        vector<int> outTime(n);

        int timer=0;

        dfs(0,-1,subtreeXor,inTime,outTime,timer,adj,nums);

        int result=INT_MAX;

        for(int u=1;u<n;u++){
            for(int v=u+1;v<n;v++){
                int xor1;
                int xor2;
                int xor3;

                if(isAncestor(u,v,inTime,outTime)){
                    xor1=subtreeXor[v];
                    xor2=subtreeXor[u]^subtreeXor[v];
                    xor3=subtreeXor[0]^xor1^xor2;
                }else if(isAncestor(v,u,inTime,outTime)){
                    xor1=subtreeXor[u];
                    xor2=subtreeXor[v]^subtreeXor[u];
                    xor3=subtreeXor[0]^xor1^xor2;
                }else{
                    xor1=subtreeXor[u];
                    xor2=subtreeXor[v];
                    xor3=subtreeXor[0]^xor1^xor2;
                }

                result=min(result,getScore(xor1,xor2,xor3));
            }
        }

        return result;
    }
};