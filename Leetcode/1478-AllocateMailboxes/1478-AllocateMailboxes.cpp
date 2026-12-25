// Last updated: 12/25/2026, 11:50:12 PM
class Solution {
public:
    int n = 0;

    // cost[i][j]: minimum distance to serve houses [i, j]
    // using one mailbox placed at their median.
    void setCosts(vector<vector<int>> &cost, vector<int> &houses) {

        // Base cases: single house = 0, two houses = their difference.
        for(int i = 0; i <= n-2; i++){
            cost[i][i+1] = houses[i+1] - houses[i];
        }

        // Removing outermost houses preserves the median.
        // Their combined distance = houses[j] - houses[i].
        // Descending i ensures cost[i+1][j-1] is ready.
        for(int i = n-1; i >= 0; i--){
            for(int j = i+2; j < n; j++){
                cost[i][j] = cost[i+1][j-1] + houses[j] - houses[i];
            }
        }
    }

    int minDistance(vector<int>& houses, int k) {
        int K = k;
        const int INF = 1e9;
        n = houses.size();

        // Nearest-mailbox assignments form contiguous groups after sorting.
        // All K mailboxes must be used: relocating an unused mailbox
        // to a house with positive distance strictly reduces total cost.
        sort(houses.begin(), houses.end());

        // Precompute group costs in O(n^2) for O(1) lookup.
        vector<vector<int>> cost(n, vector<int>(n, 0));
        setCosts(cost, houses);

        // dp[i][k]: minimum cost of partitioning houses [i, n-1]
        // into exactly k non-empty contiguous groups.
        vector<vector<int>> dp(n+1, vector<int>(K+1, INF));

        // Successful completion: no houses or mailboxes remaining.
        // All invalid states remain INF.
        dp[n][0] = 0;

        // Dependency dp[j][k-1], where j > i:
        // i must be descending; k can go in either direction.
        for(int i = n-1; i >= 0; i--){
            for(int k = 1; k <= K; k++){
                int ans = INF;

                // j: exclusive boundary of the current group.
                // j >= i+1     : current group must be non-empty.
                // n-j >= k-1   : enough houses for remaining groups.
                // j <= n-k+1   : rearranging the above inequality.
                for(int j = i+1; j <= n-k+1; j++){

                    // Current group [i, j-1] + remaining suffix [j, n-1].
                    ans = min(ans, cost[i][j-1] + dp[j][k-1]);
                }

                dp[i][k] = ans;
            }
        }

        return dp[0][K];
    }
};

// Time:  O(K * n^2)
// Space: O(n^2 + K*n) = O(n^2), since K <= n.