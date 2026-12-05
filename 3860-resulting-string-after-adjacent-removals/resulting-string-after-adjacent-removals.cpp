class Solution {
public:
    string resultingString(string s) {
        string st;
        for(int i=0;i<s.length();i++){
            if(!st.empty()){
                int diff=abs(s[i]-st.back());
                if(diff==1 || diff==25){
                    st.pop_back();
                    continue;
                }
            }
            st.push_back(s[i]);
        }
        return st;

    }
};