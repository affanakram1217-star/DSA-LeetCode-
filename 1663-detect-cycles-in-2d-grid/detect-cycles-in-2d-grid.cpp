class Solution {
public:
    int m;
    int n;

    vector<vector<int>> directions={{1,0},{-1,0},{0,-1},{0,1}};

    bool cycleDFS(int r, int c, int prev_r, int prev_c,vector<vector<char>>& grid,vector<vector<bool>> &vis){
        if(vis[r][c]==true){
            return true;
        }

        vis[r][c]=true;

        for(auto& dir: directions){
            int new_r=r+dir[0];
            int new_c=c+dir[1];

            if(new_r>=0 && new_r<m && new_c>=0 && new_c<n && grid[r][c]==grid[new_r][new_c]){
                if(new_r==prev_r && new_c==prev_c){
                    continue;
                }

                if(cycleDFS(new_r,new_c,r,c,grid,vis)){
                    return true;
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
                if(!vis[i][j] && cycleDFS(i,j,i,j,grid,vis)){
                    return true;
                }
            }
        }

        return false;
    }
};