class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n=items.size();

        //count of each factor in items
        vector<int> freq(n+1,0);
        int cheapestPrice=INT_MAX;
        for(auto& vec:items){
            int f=vec[0];
            int p=vec[1];
            freq[f]++;
            cheapestPrice=min(cheapestPrice,p);
        }

        //factorSum[f]=how many items have a factor f including itself
        vector<int> factorSum(n+1,0);
        for(int f=1;f<=n;f++){
            for(int k=f;k<=n;k+=f){
                factorSum[f]+=freq[k];
            }
        }

        //storing items which can give 2 copy and their price<2*cheapestPrice
        vector<pair<int,int>> units; //price,count

        for(auto& vec: items){
            int f=vec[0];
            int p=vec[1];

            int cnt=factorSum[f]-1; //khud f wale ko exclude karna padega

            if(cnt>0 && p<2LL*cheapestPrice){
                units.push_back({p,cnt});
            }
        }
        sort(units.begin(),units.end());

        int result=0;

        for(auto& [price,factorCnt]:units){ //2 copy dene walo ko phle process karo
            int k=min(factorCnt,budget/price);
            budget-=k*price;
            result+=2*k;
        }

        result+=budget/cheapestPrice; //bache hue budget se cheapestPrice wala item buy kiya
        return result;
    }
};