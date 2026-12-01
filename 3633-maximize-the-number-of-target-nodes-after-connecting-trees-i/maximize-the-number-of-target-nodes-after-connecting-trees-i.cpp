class Solution {
public:
    int bfs(int curr,unordered_map<int,vector<int>> &adj,int d,int N){
        queue<pair<int,int>> q;
        q.push({curr,0});
        vector<bool> vis(N,false);
        vis[curr]=true;

        int count=0;//count the target nodes

        while(!q.empty()){
            int currNode=q.front().first;
            int dist=q.front().second;

            q.pop();

            if(dist>d){
                continue;
            }
            count++;//include current node in targetNodes count

            //visit neighbors of currNode
            for(auto& ngbr:adj[currNode]){
                if(!vis[ngbr]){
                    vis[ngbr]=true;
                    q.push({ngbr,dist+1});
                }
            }
        }

        return count;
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
            result[i]=bfs(i,adj,d,N);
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