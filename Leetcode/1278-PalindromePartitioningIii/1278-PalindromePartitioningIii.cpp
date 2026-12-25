// Last updated: 12/25/2026, 11:50:23 PM
class Solution {
public:
    int n=0;
    void calculatePallindromeCost(string &s,vector<vector<int>> &cost){
        for(int i=n-1;i>=0;i--){
            for(int j=i+1;j<n;j++){
                cost[i][j]=(s[i]!=s[j])+cost[i+1][j-1];
            }
        }
    }
    int palindromePartition(string s, int k) {
        //dp[i][k] = minimal number of characters we need to change to divide the string such that substring from i to n-1 is divided in k non-empty groups and each group is a pallindrome
        //dp[i][k]=min(dp[i][k], cost[i][j]+dp[j+1][k-1]) and count of remaining elements must be at least the number of remaninig groups
        // It means that n-1-j>=k-1 =? n-j>=k => j<=n-k
        //dp[n][0] 0 as no elements are left and no group are remaining either
        n=s.size();
        int K=k;
        const int INF=1e9;
        vector<vector<int>> dp(n+1,vector<int>(K+1,INF));
        vector<vector<int>> cost(n+1,vector<int>(n+1,0));
        dp[n][0]=0;
        calculatePallindromeCost(s, cost);
        for(int i=n-1;i>=0;i--){
            for(int k=1;k<=K;k++){
                //transition
                for(int j=i;j<=n-k;j++){
                    dp[i][k]=min(dp[i][k], cost[i][j]+dp[j+1][k-1]);
                }
            }
        }
        return dp[0][K];
    }
};