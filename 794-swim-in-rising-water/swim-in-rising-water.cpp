class Solution {
public:
    vector<vector<int>> directions={{0,1},{1,0},{0,-1},{-1,0}};
    typedef pair<int,pair<int,int>> P;
    int swimInWater(vector<vector<int>>& grid) {
        int n=grid.size();

        priority_queue<P,vector<P>,greater<P>> pq;
        vector<vector<int>> result(n,vector<int>(n,INT_MAX));

        pq.push({grid[0][0],{0,0}});
        result[0][0]=grid[0][0];

        while(!pq.empty()){
            int currTime=pq.top().first;
            auto cell=pq.top().second;
            int i=cell.first;
            int j=cell.second;
            pq.pop();

            if(i==n-1 && j==n-1){
                return currTime;
            }

            if(currTime>result[i][j]){ //we have a better path
                continue;
            }

            for(auto& dir: directions){
                int i_=i+dir[0];
                int j_=j+dir[1];

                if(i_>=0 && i_<n && j_>=0 && j_<n){
                    int newTime=max(currTime,grid[i_][j_]);

                    if(newTime< result[i_][j_]){
                        result[i_][j_]=newTime;
                        pq.push({newTime,{i_,j_}});
                    }
                }
            }
        }
        return -1;
    }
};