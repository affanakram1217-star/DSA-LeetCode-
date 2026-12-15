class Solution {
public:
    int m;
    int n;
    vector<vector<int>> directions={{0,1},{1,0},{0,-1},{-1,0}};

    void dfs(int i, int j, int& r2, int& c2,vector<vector<int>>& land){
        land[i][j]=0;

        r2=max(r2,i);
        c2=max(c2,j);

        for(auto& dir: directions){
            int i_=i+dir[0];
            int j_=j+dir[1];

            if(i_>=0 && i_<m && j_>=0 && j_<n && land[i_][j_]==1){
                dfs(i_,j_,r2,c2,land);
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

                    dfs(r1,c1,r2,c2,land);
                    result.push_back({r1,c1,r2,c2});
                }
            }
        }

        return result;
    }
};