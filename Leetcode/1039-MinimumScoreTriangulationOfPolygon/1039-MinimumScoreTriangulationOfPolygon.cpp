// Last updated: 12/30/2026, 11:12:42 PM
class Solution {
public:
    int minScoreTriangulation(vector<int>& values) {
        /*
        1. DEFINITION OF TRIANGULATION
        --------------------------------
        - Divide the entire polygon into triangles.
        - Every vertex of a triangle must be a vertex
          of the original polygon.
        - No region of the polygon can remain uncovered.
        - Interiors of triangles cannot overlap.
        - Triangles can share edges and vertices.


        2. BRUTE FORCE APPROACH
        --------------------------------
        Choose any 3 distinct vertices i, j, k.

        The chosen triangle divides the remaining region
        into up to 3 smaller polygons.

        Total score = score of chosen triangle
                    + minimum score of remaining polygons.

        Problems:
        - O(n^3) choices per recursive call.
        - Up to 3 recursive subproblems.
        - One subpolygon may involve circular wrap-around.
        - Difficult to represent using a simple interval.


        3. KEY MATHEMATICAL OBSERVATION
        --------------------------------
        Every boundary edge of a convex polygon belongs
        to EXACTLY ONE triangle in any valid triangulation.

        Proof:

        (a) AT LEAST ONE TRIANGLE:

        Consider a boundary edge AB and its midpoint M.

        All other vertices lie on one side of line AB.

        A triangle containing only A or only B cannot
        cover M (neither inside nor on its boundary).

        A triangle containing neither A nor B cannot
        cover M either.

        Therefore, only a triangle containing BOTH A and B
        can cover M.

        Since a valid triangulation must cover every point
        of the polygon, at least one triangle must have AB
        as its side.

        (b) AT MOST ONE TRIANGLE:

        If two triangles share boundary edge AB, both
        triangles must lie on the same side of AB because
        the polygon lies entirely on that side.

        Their interiors would overlap, which is not allowed.

        Hence, every boundary edge belongs to exactly
        one triangle.


        4. USING THE OBSERVATION TO OPTIMIZE
        --------------------------------
        Instead of choosing all 3 vertices, specifically
        FIX the FIRST and LAST vertices of the current polygon.

        They form a boundary edge because the polygon
        is circular.

        Now choose only the third vertex k.

        Every valid triangulation must contain exactly one
        triangle having this fixed boundary edge as its side.

        Therefore, trying every possible k guarantees that
        we do not miss any valid triangulation.

        Example:
        Current polygon = {0,1,2,3,4,5,6}

        Fix vertices 0 and 6.
        Possible k = {1,2,3,4,5}.

        Suppose k = 3.

        Chosen triangle = (0,3,6)
        Remaining polygon P1 = {0,1,2,3}
        Remaining polygon P2 = {3,4,5,6}

        Recursively apply the same observation to P1 and P2.

        Benefits:
        - O(n) choices instead of O(n^3).
        - Up to 2 subproblems instead of 3.
        - Both subpolygons are contiguous intervals.
        - No circular wrap-around.


        5. WHY OPTIMAL SUBSTRUCTURE HOLDS
        --------------------------------
        For a fixed choice of k, the two remaining polygons
        can be triangulated independently.

        If either subpolygon is not optimally triangulated,
        replacing its triangulation with a better one would
        reduce the overall score.

        Therefore, an optimal solution must contain optimal
        solutions to its corresponding subproblems.

        Try every k and take the minimum.


        6. DP STATE AND TRANSITION
        --------------------------------
        dp[l][r] = minimum score to triangulate the
        subpolygon containing vertices l to r (inclusive).

        IMPORTANT:
        l and r are NOT arbitrary fixed vertices of the
        original polygon.

        They are the FIRST and LAST vertices of the
        CURRENT subpolygon, forming its boundary edge.

        Choose k from [l+1, r-1].

        dp[l][r] = min {
            dp[l][k] + dp[k][r]
            + values[l]*values[k]*values[r]
        }

        Unlike MCM, vertex k belongs to BOTH subpolygons.
        Hence dp[k][r], NOT dp[k+1][r].
        */

        const long long INF=1e18;
        int n=values.size();

        vector<vector<long long>> dp(n,vector<long long>(n,INF));

        // BASE CASES:
        // Number of vertices = r-l+1.
        // Fewer than 3 vertices cannot form a triangle.
        // Therefore, dp[l][r]=0 when r-l<=1.

        for(int i=0;i<n-1;i++){
            dp[i][i]=0;
            dp[i][i+1]=0;
        }
        dp[n-1][n-1]=0;

        // ITERATION ORDER:
        //
        // dp[l][k]: same row, smaller column.
        // Therefore, iterate r in increasing order.
        //
        // dp[k][r]: larger row, same column.
        // Therefore, iterate l in decreasing order.

        for(int l=n-1;l>=0;l--){
            for(int r=l+1;r<n;r++){
                for(int k=l+1;k<=r-1;k++){

                    dp[l][r]=min(dp[l][r],
                                 dp[l][k]
                                 +dp[k][r]
                                 +1LL*values[l]*values[k]*values[r]);
                }
            }
        }

        // Minimum score to triangulate the entire polygon.
        return dp[0][n-1];
    }
};