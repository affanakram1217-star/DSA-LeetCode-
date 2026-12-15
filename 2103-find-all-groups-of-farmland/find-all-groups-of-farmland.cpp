class Solution {
public:
    int m;
    int n;
    vector<vector<int>> directions={{0,1},{1,0},{0,-1},{-1,0}};

    void bfs(int i, int j, int& r2, int& c2,vector<vector<int>>& land){
        queue<pair<int,int>> q;
        q.push({i,j});

        while(!q.empty()){
            auto cell=q.front();
            q.pop();

            r2=max(r2,cell.first);
            c2=max(c2,cell.second);

            for(auto& dir: directions){
                int i_=cell.first+dir[0];
                int j_=cell.second+dir[1];

                if(i_>=0 && i_<m && j_>=0 && j_<n && land[i_][j_]==1){
                    land[i_][j_]=0; //mark visited
                    q.push({i_,j_});
                }
            }
        }
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m=land.size();
        n=land[0].size();

        vector<vector<int>> result;

        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(land[i][j]==1){
                    int r1=i;
                    int c1=j;
                    int r2=-1;
                    int c2=-1;

                    bfs(r1,c1,r2,c2,land);
                    result.push_back({r1,c1,r2,c2});
                }
            }
        }

        return result;
    }
};