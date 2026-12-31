// Last updated: 12/31/2026, 3:34:10 PM
class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        /*
        BRUTE FORCE:
        - Try every valid cut within the current stick piece
          as the first cut.
        - Pay the length of the current stick piece.
        - Recursively solve the two resulting pieces.
        - Minimize the total cost.

        WHY INDEPENDENT SUBPROBLEMS?
        - Once a stick is cut into two pieces, performing cuts
          on one piece cannot affect the length or cutting
          cost of the other piece.
        - Hence, choosing the FIRST cut creates two independent
          subproblems.

        KEY OBSERVATION AND MOTIVATION:
        - The stick can only be cut at coordinates given
          in the cuts array.
        - At any instance, a piece of stick is bounded by
          either previous cut coordinates or original endpoints.
        - Therefore, every possible endpoint of every possible
          stick piece belongs to cuts, along with 0 and n.

        - Instead of considering all physical coordinates
          from 0 to n, we can insert 0 and n into cuts,
          sort it, and represent intervals using its indices.

        INDICES VS COORDINATES:
        - l, r and k are indices in the modified cuts array.
        - cuts[l], cuts[r] and cuts[k] are physical coordinates.
        - Physical length = cuts[r] - cuts[l], NOT r-l.

        DP STATE:
        dp[l][r] = Minimum cost of performing all required cuts
        strictly between coordinates cuts[l] and cuts[r].

        TRANSITION:
        - Choose index k as the first cut, where l < k < r.
        - Cost of first cut = cuts[r] - cuts[l].
        - Left subproblem = dp[l][k].
        - Right subproblem = dp[k][r].

        dp[l][r] = min over all k in (l,r) of:
            dp[l][k] + cuts[r] - cuts[l] + dp[k][r]

        WHY IS k INCLUDED IN BOTH SUBPROBLEMS?
        - After cutting at cuts[k], it becomes the right
          endpoint of the left piece and the left endpoint
          of the right piece.
        - Endpoints themselves do not need to be cut again.

        BASE CASE:
        dp[l][l+1] = 0.

        - Adjacent indices in the sorted cuts array have
          no required cut between them.
        - Hence, no further cutting cost is incurred.
        - l == r is never generated because l < k < r.

        INITIALIZATION:
        - Initialize dp with INF because we are minimizing.
        - Explicitly initialize the known base cases with 0.

        ITERATION ORDER:
        - dp[l][k] has a smaller right index.
          Therefore, iterate r in increasing order.
        - dp[k][r] has a larger left index.
          Therefore, iterate l in decreasing order.
        - Start r from l+2 because r=l+1 is a base case.

        - Starting l from m-1 is perfectly valid.
          The first two iterations simply do no work.
        */

        const int INF=1e9;

        cuts.push_back(0);
        cuts.push_back(n);
        sort(cuts.begin(),cuts.end());

        int m=cuts.size();

        vector<vector<int>> dp(m,vector<int>(m,INF));

        // No required cuts between adjacent markings.
        for(int i=0;i<m-1;i++){
            dp[i][i+1]=0;
        }

        for(int l=m-1;l>=0;l--){
            for(int r=l+2;r<m;r++){
                for(int k=l+1;k<r;k++){
                    dp[l][r]=min(dp[l][r],
                        dp[l][k]
                        + cuts[r]-cuts[l]
                        + dp[k][r]);
                }
            }
        }

        return dp[0][m-1];
    }
};