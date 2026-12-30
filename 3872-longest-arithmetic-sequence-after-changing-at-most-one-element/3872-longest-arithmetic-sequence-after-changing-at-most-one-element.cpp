class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<long long> d(n - 1);
        vector<int> left(n - 1, 1), right(n - 1, 1);

        for (int i = 0; i < n - 1; i++) {
            d[i] = 1LL * nums[i + 1] - nums[i];
            if (i > 0 && d[i] == d[i - 1])
                left[i] = left[i - 1] + 1;
        }

        for (int i = n - 3; i >= 0; i--) {
            if (d[i] == d[i + 1])
                right[i] = right[i + 1] + 1;
        }

        int ans = 2;

        for (int i = 0; i < n - 1; i++)
            ans = max(ans, left[i] + 1);

        ans = min(n, ans + 1);

        for (int i = 1; i < n - 1; i++) {
            int l = (i >= 2) ? left[i - 2] : 0;
            int r = (i + 1 < n - 1) ? right[i + 1] : 0;

            ans = max(ans, l + 2);
            ans = max(ans, r + 2);

            long long sum = 1LL * nums[i - 1] + nums[i + 1];

            if (sum % 2 == 0) {
                long long diff = (1LL * nums[i + 1] - nums[i - 1]) / 2;

                if (l > 0 && d[i - 2] != diff) l = 0;
                if (r > 0 && d[i + 1] != diff) r = 0;

                ans = max(ans, l + r + 3);
            }
        }

        return min(ans, n);
    }
};