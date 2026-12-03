class Solution {
public:
    int maxCandies(vector<int>& status, vector<int>& candies, vector<vector<int>>& keys, vector<vector<int>>& containedBoxes, vector<int>& initialBoxes) {
        int candiesCollected=0;
        unordered_set<int> vis;
        unordered_set<int> foundBoxes;

        queue<int> q;

        for(int& box: initialBoxes){
            foundBoxes.insert(box);
            if(status[box]==1){
                q.push(box);
                vis.insert(box);
                candiesCollected+=candies[box];
            }
        }

        while(!q.empty()){
            int box=q.front();
            q.pop();

            for(int& insideBox: containedBoxes[box]){
                foundBoxes.insert(insideBox);
                if(status[insideBox]==1 && !vis.count(insideBox)){
                    q.push(insideBox);
                    vis.insert(insideBox);
                    candiesCollected+=candies[insideBox];
                }
            }

            for(int& boxKey: keys[box]){
                status[boxKey]=1;
                if(foundBoxes.count(boxKey) && !vis.count(boxKey)){
                    q.push(boxKey);
                    vis.insert(boxKey);
                    candiesCollected+=candies[boxKey];
                }
            }
        }
        
        return candiesCollected;
    }
};