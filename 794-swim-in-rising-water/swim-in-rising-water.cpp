class Solution {
public:
    int n;
    vector<vector<int>> directions={{0,1},{1,0},{0,-1},{-1,0}};

    bool PossibleToReach(int i,int j,vector<vector<int>>& grid,int t){
        queue<pair<int,int>> q;
        vector<vector<bool>> vis(n,vector<bool>(n,false));
        q.push({i,j});
        vis[i][j]=true;

        while(!q.empty()){
            auto[r,c]=q.front();
            q.pop();

            if(r==n-1 && c==n-1){
                return true;
            }

            for(auto& dir: directions){
                int nr=r+dir[0];
                int nc=c+dir[1];

                if(nr>=0 && nr<n && nc>=0 && nc< n && grid[nr][nc]<=t && vis[nr][nc]==false){
                    q.push({nr,nc});
                    vis[nr][nc]=true;
                }
            }
        }

        return false;
    }

    int swimInWater(vector<vector<int>>& grid) {
        n=grid.size();

        int l=grid[0][0];
        int r=n*n-1;

        int result=n*n-1;

        while(l<=r){
            int mid=l+(r-l)/2;
            if(PossibleToReach(0,0,grid,mid)){
                result=mid;
                r=mid-1;
            }else{
                l=mid+1;
            }
        }
        return result;    
    }
};