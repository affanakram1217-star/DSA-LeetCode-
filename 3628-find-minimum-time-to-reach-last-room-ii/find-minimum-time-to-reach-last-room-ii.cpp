class Solution {
public:
    typedef pair<int,pair<int,int>> P;
    vector<vector<int>> directions={{0,1},{0,-1},{1,0},{-1,0}};
    int minTimeToReach(vector<vector<int>>& moveTime) {
        int m=moveTime.size();
        int n=moveTime[0].size();

        vector<vector<int>> result(m,vector<int>(n,INT_MAX));
        priority_queue<P,vector<P>,greater<P>> pq;
        pq.push({0,{0,0}});
        result[0][0]=0;

        while(!pq.empty()){
            int currTime=pq.top().first;
            auto cell=pq.top().second;
            pq.pop();

            int i=cell.first;
            int j=cell.second;

            if(i==m-1 && j==n-1){
                return currTime;
            }

            for(auto& dir: directions){
                int i_=i+dir[0];
                int j_=j+dir[1];

                if(i_>=0 && i_<m && j_>=0 && j_<n){
                    int moveCost=(i_+j_)%2==0?2:1;
                    int waitTime=max(moveTime[i_][j_]-currTime,0);
                    int finalTime=currTime+waitTime+moveCost;

                    if(result[i_][j_]>finalTime){
                        result[i_][j_]=finalTime;
                        pq.push({finalTime,{i_,j_}});
                    }
                }
            }
        }

        return result[m-1][n-1];
    }
};