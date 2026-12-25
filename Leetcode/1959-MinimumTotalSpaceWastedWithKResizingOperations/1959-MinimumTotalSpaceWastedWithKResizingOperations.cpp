// Last updated: 12/25/2026, 11:50:00 PM
class Solution {
public:
    int minSpaceWastedKResizing(vector<int>& nums, int k) {
        /*
         * Problem Modelling:
         * Between two consecutive resizes, capacity remains constant.
         * Therefore, each resize represents a partition boundary.
         * At most K resizes => At most K+1 contiguous groups.
         *
         * Optimal Group Capacity:
         * Capacity < group maximum is invalid.
         * Capacity > group maximum causes unnecessary wastage.
         * Hence, optimal capacity = group maximum.
         *
         * Exactly vs At Most:
         * Splitting a group never increases wastage because
         * neither resulting group's maximum can exceed the original maximum.
         * Hence, an optimal solution with exactly K+1 groups exists.
         */

        const int INF=1e9;
        int n=nums.size();
        int K=k;
        int G=K+1;

        // dp[i][g]: Minimum total wastage when partitioning
        // suffix [i,n-1] into exactly g non-empty groups.
        vector<vector<int>> dp(n+1,vector<int>(G+1,INF));

        // Only an empty suffix with zero groups has zero cost.
        // All other invalid states remain INF.
        dp[n][0]=0;

        // First Difference Rule:
        // Dependency dp[j+1][g-1] belongs to a later row.
        // Hence, i must decrease; g can go in either direction.
        for(int i=n-1;i>=0;i--){
            for(int g=1;g<=G;g++){

                // Running aggregates for current group [i,j].
                int currentMax=-INF;
                int currentSum=0;
                int numberOfElements=0;

                // Leave at least g-1 elements for remaining groups.
                // n-j-1 >= g-1 => j <= n-g.
                for(int j=i;j<=n-g;j++){
                    currentMax=max(currentMax,nums[j]);
                    currentSum+=nums[j];
                    numberOfElements++;

                    // Algebraic simplification:
                    // sum(maximum - element) = size * maximum - sum.
                    // Running aggregates calculate group cost in O(1).

                    // Transition: Current group cost + optimal suffix cost.
                    dp[i][g]=min(dp[i][g],
                        numberOfElements*currentMax-currentSum
                        +dp[j+1][g-1]);
                }
            }
        }

        return dp[0][G];
    }
};

// Time: O(G * n^2)
// Space: O(G * n)