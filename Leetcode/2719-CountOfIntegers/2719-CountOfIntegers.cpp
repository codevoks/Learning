// Last updated: 12/25/2026, 11:49:52 PM
class Solution {
public:
    const int mod=1e9+7;
    int helper(string num, int min_sum, int max_sum){
        int l=num.size();
        vector<vector<vector<int>>> dp(l+1,vector<vector<int>>(2,vector<int>(max_sum+1)));
        dp[0][1][0]=1;
        for(int pos=1;pos<=l;pos++){
            for(int prevTight=0;prevTight<=1;prevTight++){
                for(int prevSum=0;prevSum<=max_sum;prevSum++){
                    int currentDigitOfN=num[pos-1]-'0';
                    int prevPos=pos-1;
                    int limit=prevTight?currentDigitOfN:9;
                    for(int digit=0;digit<=limit;digit++){
                        int currentTight=prevTight && (digit==currentDigitOfN);
                        int currentSum=prevSum+digit;
                        if(currentSum>max_sum){
                            continue;
                        }
                        dp[pos][currentTight][currentSum]+=(dp[prevPos][prevTight][prevSum])%mod;
                        dp[pos][currentTight][currentSum]%=mod;
                    }
                }
            }
        }
        int ans=0;
        for(int sum=min_sum;sum<=max_sum;sum++){
            ans+=(dp[l][0][sum]+dp[l][1][sum])%mod;
            ans%=mod;
        }
        return ans;
    }
    int checkL(string num2, int min_sum, int max_sum){
        int sum=0;
        for(int i=0;i<num2.size();i++){
            sum+=(num2[i]-'0');
        }
        return (sum>=min_sum && sum<=max_sum);
    }
    int count(string num1, string num2, int min_sum, int max_sum) {
        int R=helper(num2,min_sum,max_sum);
        int L=helper(num1,min_sum,max_sum);
        int validL=checkL(num1,min_sum,max_sum);
        int ans= (R-L+validL+mod)%mod;
        return ans;
    }
};