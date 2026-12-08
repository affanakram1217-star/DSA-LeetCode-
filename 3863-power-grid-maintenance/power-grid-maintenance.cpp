//Approach-3 (Using DSU)
//T.C : O((n+c+q)×α(c)), n = connections.size(), c = number of nodes, q = number of queries
//S.C : O(n + c + q)
class Solution {
public:

    vector<int> parent;
    vector<int> rank;

    int Find(int x){
        if(x == parent[x]) 
            return x;
        
        return parent[x] = Find(parent[x]);
    }

    void Union(int x, int y){
        int x_par = Find(x);
        int y_par = Find(y);

        if(x_par == y_par)
            return;

        if(rank[x_par] > rank[y_par]){
            parent[y_par] = x_par;
            rank[x_par]++;
        }
        else if(rank[x_par] < rank[y_par]){
            parent[x_par] = y_par;
            rank[y_par]++;
        }
        else{
            parent[y_par] = x_par;
            rank[x_par]++;
        }
    }

    vector<int> processQueries(int c, vector<vector<int>>& connections, vector<vector<int>>& queries) {
        vector<int> result;
        int n = connections.size();
        
        rank.resize(c+1, 0);
        parent.resize(c+1);
        for(int i = 1; i <= c; i++) {
            parent[i] = i;
        }


        for(auto& edge : connections) {
            int u = edge[0];
            int v = edge[1];
            Union(u, v);
        }

        unordered_map<int, set<int>> mp; //id -> {ordered set of nodes}
        vector<int> nodeId(c+1);

        for(int i = 1;i <= c; i++){
            int par = Find(i);
            mp[par].insert(i);
            nodeId[i] = par;
        }

        for(auto& query : queries){
            int type = query[0]; //1, 2
            int node = query[1]; //station/node
            int id = nodeId[node];

            if(type == 1) {
                if(mp[id].find(node) != mp[id].end()){
                    result.push_back(node);
                } else if(!mp[id].empty()) {
                    result.push_back(*mp[id].begin());
                } else {
                    result.push_back(-1);
                }
            }
            else {
                mp[id].erase(node);
            }
        }

        return result;

    }
};