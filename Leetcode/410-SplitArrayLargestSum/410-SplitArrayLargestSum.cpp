// Last updated: 12/25/2026, 11:51:52 PM
/*
 * LeetCode 410: Split Array Largest Sum
 * Status: AC. Complexity: O(N * K * log S), S = sum of nums
 *
 * =====================================================================
 * PROBLEM KA PATTERN (interview mein pehla sentence yahi bolna)
 * =====================================================================
 * "Maximum ko minimise karo" ya "minimum ko maximise karo" dikhe, toh
 * answer par binary search. Sawaal badal jaata hai:
 *   "kya X ke andar ho sakta hai?" (haan/na)
 * Ye haan/na monotone hai: X badhao toh haan hi rehta hai. Isliye pehla
 * haan dhoondna kaafi hai.
 *
 * Isi pattern ke aur problems:
 *   Capacity To Ship Packages, Koko Eating Bananas, Painter's Partition,
 *   Allocate Books, Aggressive Cows, Minimum Days to Make Bouquets.
 *
 * =====================================================================
 * HONEST NOTE (interview ke liye)
 * =====================================================================
 * Is problem ka asli sasta solution greedy check hai:
 *   check(X): array ko left se kaato, sum X se upar jaaye toh naya tukda.
 *   Tukde <= K ho toh haan. Total O(N log S).
 * Pehle wahi bolo. Ye DP wala check tab kaam aata hai jab greedy chalta
 * hi nahi (cost sirf sum nahi hoti, ya exactly K tukde chahiye). Is
 * problem par ye DP seekhne ke liye tha: tools neeche likhe hain.
 *
 * =====================================================================
 * 5 TOOLS JO AUR PROBLEMS MEIN BHI CHALENGE
 * =====================================================================
 * 1. BINARY SEARCH ON ANSWER
 *    low = max element (koi tukda isse chhota nahi ho sakta)
 *    high = total sum (ek hi tukda)
 *
 * 2. SUFFIX DP: dp[i][k] = "i se end tak k tukde, har tukda <= mid"
 *    Base: dp[n][0] = 1. Khali tukda nahi banta, bacha element bhi nahi.
 *
 * 3. SLIDING WINDOW / TWO POINTERS (R pointer)
 *    Numbers non negative hain, isliye tukde ka sum lamba karne par
 *    ghat-ta nahi. Valid j ek lagataar block hain: i se R tak.
 *    R sirf ek taraf chalta hai, toh poore loop mein total O(N).
 *    Ye shart negative numbers par toot jaati hai.
 *
 * 4. "RANGE MEIN KOI TRUE HAI?" = SUFFIX COUNT (cnt)
 *    Boolean array ka prefix/suffix sum rakho. Range ka count = do
 *    values ka farak. Count > 0 matlab koi true. O(N) loop se O(1).
 *    Ye trick range OR, range any, "koi bhi ek valid hai kya" mein chalti.
 *
 * 5. LOOP ORDER
 *    dp[i] ko neeche ki rows (i+1...) chahiye, isliye i peeche se chalta
 *    hai. cnt bhi usi order mein banta hai. Ek hi i par k ka order
 *    matter nahi karta kyunki row i ke boxes ek doosre ko nahi padhte.
 *
 * =====================================================================
 * MERI GALTIYAN (inhe dobara mat dohrana)
 * =====================================================================
 * 1. for loop mein i-- ki jagah i++ likha. Direction pehle socho.
 * 2. while ki jagah if lagaya. Ek baar nikalne se window fit nahi hoti.
 *    Sliding window mein shrink hamesha while se.
 * 3. R+1 vs R+2 wala off by one. R pehle tukde ka AAKHRI element hai,
 *    doosra tukda R+1 se shuru hota hai, toh dp ki rows i+1 se R+1 hain,
 *    aur suffix total se ghatate waqt range ke THEEK BAAD wali row yaani
 *    R+2. Range ke j aur dp ki row (j+1) ko alag rakho.
 *    Chhota test: i = n-1, R = i. Range khali nahi honi chahiye.
 * 4. "Pehla tukda non empty" ka matlab j = i bhi valid hai (ek element).
 *    Range se i hata diya tha, jabki j i se shuru hota hai.
 * 5. cnt[i][0] = 0 likha tha. Column 0 mein baaki sab rows par bhi 1
 *    chahiye (suffix mein dp[n][0] = 1 dikhta hai).
 * 6. Concept samajhne se pehle code likhne ki koshish. Pehle sawaal
 *    poochho: "kaunsi cheez har k par dobara nikal rahi hai?"
 *
 * =====================================================================
 * OPTIMISATION KAISE SOCHA (yahi interview mein bolna)
 * =====================================================================
 * Purani line: dp[i][k] = OR over j in [i..n-k] of
 *                 (sum[i][j] <= mid && dp[j+1][k-1])
 *  a) sum[i][j] <= mid mein k hai hi nahi, toh har k par dobara kyun?
 *  b) j badhane par sum ghat-ta nahi, toh valid j = i se R tak.
 *     Row ka shape: pehle saare haan, phir saare na. Ek number kaafi (R).
 *  c) R sliding window se O(1) amortised.
 *  d) Baaki bacha: "dp[i+1 ... R+1][k-1] mein koi 1?" Suffix count se O(1).
 * Result: O(N^2 K log S) se O(N K log S).
 *
 * Space: dp aur cnt dono (N+2) x (K+1). Chaho toh dp hata sakte ho,
 * kyunki dp[i][k] sirf cnt se bana hai.
 */
class Solution {
public:
    int n = 0;
    int K = 0;   // K = total tukde (fixed). Andar wala k = abhi kitne bache hain.

    // check(mid): kya array ko exactly K tukdon mein tod sakte hain
    // jisme har tukda <= mid ho?
    int check(int mid, vector<int>& nums) {
        // dp[i][k]: i se end tak ke elements k tukdon mein, har tukda <= mid?
        vector<vector<int>> dp(n + 1, vector<int>(K + 1, 0));

        // cnt[i][k]: column k mein row i se neeche (end tak) kitne dp true.
        // n+2 rows isliye, kyunki cnt[R+2] padhna padta hai aur R max n-1.
        vector<vector<int>> cnt(n + 2, vector<int>(K + 1, 0));

        // Base: n elements khatam aur 0 tukde bache. Wahi ek sach hai.
        dp[n][0] = 1;
        cnt[n][0] = 1;

        // Column 0 ka suffix sum: dp[i][0] = 0 (i < n), toh har row par 1.
        for (int i = n - 1; i >= 0; i--) {
            cnt[i][0] += cnt[i + 1][0];
        }

        long long window = 0;   // sum of nums[i..R]
        int R = n - 1;          // loop ke BAHAR. Andar daloge toh O(N^2).

        for (int i = n - 1; i >= 0; i--) {
            // Naya element left se andar.
            window += nums[i];
            // Bhaari ho gaya, right se nikalo. while hi chahiye, if nahi.
            while (window > mid) {
                window -= nums[R];
                R--;
            }
            // Ab i se R tak ka har j valid hai (pehla tukda <= mid).
            // Agar nums[i] > mid hota toh R = i-1, range khali, dp = 0.

            for (int k = 1; k <= K; k++) {
                // Pehla tukda [i..j], j in [i..R]. Baaki dp[j+1][k-1].
                // Rows i+1 se R+1. Ghatana R+2 se (range ke theek baad).
                dp[i][k] = (cnt[i + 1][k - 1] - cnt[R + 2][k - 1]) > 0;

                // Suffix total: neeche wala + apna.
                cnt[i][k] = dp[i][k] + cnt[i + 1][k];
            }
        }
        return dp[0][K];
    }

    int splitArray(vector<int>& nums, int k) {
        n = nums.size();
        K = k;

        // low = 0 bhi chalta hai (window khali ho toh dp 0 aata hai),
        // par max element se shuru karna saaf aur thoda tez hai.
        int low = 0;
        int high = 0;
        for (auto it : nums) {
            high += it;   // max 1000 * 10^6 = 10^9, int mein aa jaata hai
        }

        int ans = 0;
        // Pehla haan dhoondo: haan mile toh left jao (aur chhota try karo).
        while (low <= high) {
            int mid = low + (high - low) / 2;   // overflow safe
            if (check(mid, nums)) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans;
    }
};