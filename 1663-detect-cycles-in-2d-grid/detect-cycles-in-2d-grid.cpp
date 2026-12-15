class Solution {
public:
    int m;
    int n;

    vector<vector<int>> directions={{1,0},{-1,0},{0,-1},{0,1}};

    bool cycleBFS(int r, int c, vector<vector<char>>& grid, vector<vector<bool>> &vis){
        queue<tuple<int, int, int, int>> q;
        q.push({r,c,-1,-1});
        vis[r][c]=true;

        while(!q.empty()){
            auto [curr_r,curr_c,prev_r,prev_c]=q.front();
            q.pop();

            for(auto& dir: directions){
                int new_r=curr_r+dir[0];
                int new_c=curr_c+dir[1];

                if(new_r>=0 && new_r<m && new_c>=0 && new_c<n && grid[curr_r][curr_c]==grid[new_r][new_c]){
                    if(new_r==prev_r && new_c==prev_c){
                        continue;
                    }
                    if(vis[new_r][new_c]==true){
                        return true;
                    }

                    vis[new_r][new_c]=true;

                    q.push({new_r,new_c,curr_r,curr_c});
                }                
            }
        }
        return false;
    }

    bool containsCycle(vector<vector<char>>& grid) {
        m=grid.size();
        n=grid[0].size();

        vector<vector<bool>> vis(m,vector<bool>(n,false));

        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(!vis[i][j] && cycleBFS(i,j,grid,vis)){
                    return true;
                }
            }
        }

        return false;
    }
};