class Solution {
public:
    int n;
    vector<vector<int>> directions={{0,1},{1,0},{0,-1},{-1,0}};

    bool PossibleToReach(int i,int j,vector<vector<int>>& grid,int t,vector<vector<bool>> &vis){
        if(i<0 || i>=n || j<0 || j>=n || grid[i][j]>t || vis[i][j]==true){
            return false;
        }

        vis[i][j]=true;

        if(i==n-1 && j==n-1){
            return true;
        }

        for(auto& dir: directions){
            int i_=i+dir[0];
            int j_=j+dir[1];

            if(PossibleToReach(i_,j_,grid,t,vis)){
                return true;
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
            vector<vector<bool>> vis(n,vector<bool>(n,false));

            if(PossibleToReach(0,0,grid,mid,vis)){
                result=mid;
                r=mid-1;
            }else{
                l=mid+1;
            }
        }
        return result;    
    }
};