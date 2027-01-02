class Solution {
public:
    int secondHighest(string s) {
        int largest=-1;
        int secondlargest=-1;

        for(char& ch: s){
            if(isdigit(ch)){
                int val=ch-'0';

                if(val>largest){
                    secondlargest=largest;
                    largest=val;

                }else if(val< largest && val > secondlargest){
                    secondlargest=val;
                }
            }
        }

        return secondlargest;
    }
};