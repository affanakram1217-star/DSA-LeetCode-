class Solution {
public:
    int dfs(int curr,unordered_map<int,vector<int>> &adj,int d, int currNodeKaParent){
        if(d<0){
            return 0;
        }

        int cnt=1; //including the node itself

        for(auto& ngbr:adj[curr]){
            if(ngbr!=currNodeKaParent){
                cnt+=dfs(ngbr,adj,d-1,curr);
            }
        }

        return cnt;
    }

    vector<int> findCount(vector<vector<int>>& edges, int d){
        int N=edges.size()+1;

        unordered_map<int,vector<int>> adj;
        for(auto& edge: edges){
            int u=edge[0];
            int v=edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> result(N);

        for(int i=0;i<N;i++){
            result[i]=dfs(i,adj,d,-1);
        }

        return result;
    }

    vector<int> maxTargetNodes(vector<vector<int>>& edges1, vector<vector<int>>& edges2, int k) {
        
        vector<int> result1=findCount(edges1, k);
        vector<int> result2=findCount(edges2, k-1);

        int maxTargetNodesCount=*max_element(result2.begin(),result2.end());

        for(int i=0;i<result1.size();i++){
            result1[i]+=maxTargetNodesCount;
        }

        return result1;
    }
};