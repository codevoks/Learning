// Last updated: 12/25/2026, 11:51:13 PM
class Solution {
public:
    double largestSumOfAverages(vector<int>& nums, int k) {
        /*
        WHY EXACTLY K INSTEAD OF AT MOST K?

        Split any group into two groups with lengths p, q
        and averages a, b respectively.

        Before split: S1 = (p*a + q*b)/(p+q)
        After split:  S2 = a+b

        S2-S1 = (a*q + b*p)/(p+q) > 0
        since a, b, p, q are positive.

        Hence, every split increases the score.
        If groups < K <= n, another split is always possible.
        Therefore, exactly K groups are optimal.

        If negatives are allowed, this guarantee fails.
        Answer then becomes max(dp[0][1], ..., dp[0][K]).
        */

        // State: dp[i][k] = maximum sum of averages of
        // nums[i...n-1] using exactly k non-empty groups.

        // Transition:
        // dp[i][k] = max{average(i,j) + dp[j+1][k-1]}

        // Base cases:
        // dp[n][0] = 0   : successful completion
        // dp[n][k] = -INF: no elements, groups left (k>0)
        // dp[i][0] = -INF: elements left, no groups (i<n)
        // dp[i][k] = -INF: insufficient elements (n-i<k)

        const int INF = 1e9;
        int n = nums.size();
        int K = k;

        vector<int> prefix(n, 0);
        prefix[0] = nums[0];

        for(int i=1; i<n; i++){
            prefix[i] = nums[i] + prefix[i-1];
        }

        // -INF handles impossible states and prevents initial
        // zero from dominating negative candidate scores.
        vector<vector<double>> dp(n+1, vector<double>(K+1, -INF));
        dp[n][0] = 0;

        // j+1 > i: later rows must be ready, hence i decreases.
        // k can go either way since dependencies are in later rows.
        for(int i=n-1; i>=0; i--){
            for(int k=1; k<=K; k++){

                // Remaining elements >= remaining groups
                // n-1-j >= k-1 => j <= n-k
                for(int j=i; j<=n-k; j++){
                    double sumOfSubArray =
                        prefix[j] - (i>0 ? prefix[i-1] : 0);

                    double average = sumOfSubArray/(j-i+1);

                    dp[i][k] = max(dp[i][k],
                                   average + dp[j+1][k-1]);
                }
            }
        }

        return dp[0][K];
    }
};

// Time: O(n^2 * K)
// Space: O(n * K)