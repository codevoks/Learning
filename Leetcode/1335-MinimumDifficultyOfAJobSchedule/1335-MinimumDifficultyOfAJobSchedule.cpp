// Last updated: 12/25/2026, 11:50:20 PM
class Solution {
public:
    int minDifficulty(vector<int>& jobDifficulty, int d) {
        //dp[i][d]=minimum difficulty of a job schedule for a subarray from index i to n-1, and d days
        //dp[n][0]=0 as no number is left and all groups are finished
        //dp[i][d]=min(max[i...j]+dp[j+1][d-1])
        //the number of remaining elements must be at least as much as the number of remaninig days/groups
        // n-1-j>=d-1 => n-d>=j
        //answer is in dp[0][D]
        int n=jobDifficulty.size();
        int D=d;
        const int INF=1e9;
        vector<vector<int>> dp(n+1,vector<int>(D+1,INF));
        dp[n][0]=0;
        for(int i=n-1;i>=0;i--){
            for(int d=1;d<=D;d++){
                //transition
                int jobDifficultyOfCurrentDay=-INF;
                for(int j=i;j<=n-d;j++){
                    jobDifficultyOfCurrentDay=max(jobDifficultyOfCurrentDay, jobDifficulty[j]);
                    dp[i][d]=min(dp[i][d], jobDifficultyOfCurrentDay + dp[j+1][d-1]);
                }
            }
        }
        return dp[0][D]>=INF?-1:dp[0][D];
    }
};