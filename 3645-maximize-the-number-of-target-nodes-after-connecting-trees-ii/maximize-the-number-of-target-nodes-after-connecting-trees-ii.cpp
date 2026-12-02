class Solution {
public:
    unordered_map<int,vector<int>> getAdj(vector<vector<int>>& edges){
        unordered_map<int,vector<int>> adj;

        for(auto& edge: edges){
            int u=edge[0];
            int v=edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        return adj;
    }

    void dfs(int curr,int parent,unordered_map<int,vector<int>> &adj,vector<int> &mark, int &countZero, int &countOnes){
        if(mark[curr]==0){
            countZero++;
        }else{
            countOnes++;
        }

        for(auto& ngbr: adj[curr]){
            if(ngbr!=parent){
                mark[ngbr]=(mark[curr]==0)?1:0;
                dfs(ngbr,curr,adj,mark,countZero,countOnes);
            }
        }
    }

    vector<int> maxTargetNodes(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        int N=edges1.size()+1;
        int M=edges2.size()+1;

        unordered_map<int,vector<int>> adj1=getAdj(edges1);
        unordered_map<int,vector<int>> adj2=getAdj(edges2);

        vector<int> markA(N,-1);
        int zerosCntA=0;
        int onesCntA=0;
        markA[0]=0;
        dfs(0,-1,adj1,markA,zerosCntA,onesCntA);

        vector<int> markB(M,-1);
        int zerosCntB=0;
        int onesCntB=0;
        markB[0]=0;
        dfs(0,-1,adj2,markB,zerosCntB,onesCntB);

        int maxTargetNodesfromTree2=max(zerosCntB,onesCntB);

        vector<int> result(N);

        for(int i=0;i<N;i++){
            result[i]=(markA[i]==0?zerosCntA:onesCntA)+maxTargetNodesfromTree2;
        }

        return result;


    }
};