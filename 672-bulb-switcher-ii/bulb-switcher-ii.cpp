class Solution {
public:
    int flipLights(int n, int presses) {
        if(presses==0){
            return 1;
        }

        if(n==1){
            return 2;
        }

        if(n==2){
            if(presses==1){
                return 3;
            }
            return 4;
        }
        
        if(n>=3 && presses==1){
            return 4;
        }else if(n>=3 && presses==2){
            return 7;
        }

        return 8;


    }
};