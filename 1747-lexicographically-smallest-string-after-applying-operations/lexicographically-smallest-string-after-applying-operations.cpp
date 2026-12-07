class Solution {
public:
    void rotate(string& curr,int b){
        reverse(begin(curr),end(curr));
        reverse(begin(curr),begin(curr)+b);
        reverse(begin(curr)+b,end(curr));
    }
    string findLexSmallestString(string s, int a, int b) {
        string smallestStr=s;

        queue<string> q;
        unordered_set<string> vis;
        q.push(s);
        vis.insert(s);

        while(!q.empty()){
            string curr=q.front();
            q.pop();

            if(smallestStr>curr){
                smallestStr=curr;
            }

            //add operation
            string temp=curr;
            for(int i=1;i<temp.length();i+=2){
                temp[i]=((temp[i]-'0'+a)%10)+'0';
            }

            if(!vis.count(temp)){
                q.push(temp);
                vis.insert(temp);
            }

            //rotate operation
            rotate(curr,b);
            if(!vis.count(curr)){
                q.push(curr);
                vis.insert(curr);
            }
        }

        return smallestStr;
    }
};