// Last updated: 12/25/2026, 11:49:38 PM
class Solution {
public:
    long long maximumStrength(vector<int>& nums, int k) {
        const long long INF = 1e18;
        int n = nums.size(), K = k;

        // dp[i][k][s] = maximum additional strength from [i, n-1]
        // while completing exactly k groups.
        // s = 1: a non-empty group is already active.
        // s = 0: no active group.
        // k includes the active group, if any.

        vector<vector<vector<long long>>> dp(
            n+1, vector<vector<long long>>(
                K+1, vector<long long>(2, -INF)
            )
        );

        // No remaining groups: skip all remaining elements.
        for(int i = 0; i <= n; i++){
            dp[i][0][0] = 0;
        }

        // No elements left: close the last active group.
        // Its contribution has already been accounted for.
        dp[n][1][1] = 0;

        // i decreases: dependency on i+1.
        // k increases: dependency on k-1 at the same i.
        for(int i = n-1; i >= 0; i--){
            for(int k = 1; k <= K; k++){
                for(int s = 0; s <= 1; s++){

                    // Account for contribution when including an element.
                    // 1LL prevents integer overflow.
                    long long contribution =
                        1LL * ((k%2) ? k : -k) * nums[i];

                    if(s){
                        dp[i][k][1] = max(
                            dp[i][k-1][0], 
                            // Close without consuming nums[i].

                            contribution + dp[i+1][k][1]
                            // Extend the active group.
                        );
                    }else{
                        dp[i][k][0] = max(
                            contribution + dp[i+1][k][1],
                            // Start a new group; k remains unchanged.

                            dp[i+1][k][0]
                            // Skip the current element.
                        );
                    }
                }
            }
        }

        return dp[0][K][0];
    }
};