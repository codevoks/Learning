// Last updated: 12/25/2026, 11:52:15 PM
class Solution {
public:
    int countDigitOne(int n) {
        //tight is needed as we've a upper limit on what numbers are relevant to us
        //dp[pos][tight]=total number of times digit 1 appears upto position=pos, tight=tight
        //if we are adding digit 1 then dp[pos][tight]=dp[prevPos][prevTight]+1
        //if we are not adding digit 1 then dp[pos][tight]=dp[prevPos][prevTight]
        string N=to_string(n);
        int l=N.size();
        vector<vector<int>> dp(l+1,vector<int>(2));
        vector<vector<int>> count(l+1,vector<int>(2));
        count[0][0]=0;
        count[0][1]=1;
        for(int pos=1;pos<=l;pos++){
            for(int prevTight=0;prevTight<=1;prevTight++){
                int currentDigitOfN=N[pos-1]-'0';
                int prevPos=pos-1;
                int limit=prevTight?currentDigitOfN:9;
                for(int digit=0;digit<=limit;digit++){
                    int tight=prevTight && (digit==currentDigitOfN);
                    if(digit==1){
                        dp[pos][tight]+=(dp[prevPos][prevTight]+count[prevPos][prevTight]);
                    }else{
                        dp[pos][tight]+=(dp[prevPos][prevTight]);
                    }
                    count[pos][tight]+=count[prevPos][prevTight];
                }
            }
        }
        return dp[l][1]+dp[l][0];
    }
};


/*
01 - 1
10 - 1
11 - 2
12 - 1
13 - 1
*/