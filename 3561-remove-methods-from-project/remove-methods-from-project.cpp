class Solution {
public:
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        // unordered_map<int,vector<int>> adj;
        vector<vector<int>> adj(n);
        vector<int> indegree(n);

        for(auto& edge: invocations){
            int u=edge[0];
            int v=edge[1];

            adj[u].push_back(v);
            indegree[v]++;
        }

        queue<int> q;
        q.push(k);
        vector<bool> suspicious(n,false);

        suspicious[k]=true;

        while(!q.empty()){
            int node=q.front();
            q.pop();

            for(auto& ngbr: adj[node]){
                indegree[ngbr]--;
                if(!suspicious[ngbr]){
                    q.push(ngbr);
                    suspicious[ngbr]=true;
                }
            }
        }

        vector<int> result;
        bool noRemove=false;
        for(int i=0;i<n;i++){
            if(suspicious[i]==true && indegree[i]!=0){
                noRemove=true;
                break;
            }

            if(!suspicious[i]){
                result.push_back(i);
            }
        }

        
        if(noRemove){
            vector<int> vec(n);
            for(int i=0;i<n;i++){
                vec[i]=i;
            }
            return vec;
        }

        return result;
    }
};