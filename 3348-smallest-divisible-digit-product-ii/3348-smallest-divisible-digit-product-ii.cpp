class Solution {
public:
    int a, b, c, d;
    vector<int> dp;

    int getId(int x, int y, int z, int w) {
        return (((x * (b + 1) + y) * (c + 1) + z) * (d + 1) + w);
    }

    int solve(int x, int y, int z, int w) {
        if (x == 0 && y == 0 && z == 0 && w == 0)
            return 0;

        int &res = dp[getId(x, y, z, w)];

        if (res != -1)
            return res;

        res = 1000000;

        int f[10][4] = {
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {1, 0, 0, 0},
            {0, 1, 0, 0},
            {2, 0, 0, 0},
            {0, 0, 1, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 1},
            {3, 0, 0, 0},
            {0, 2, 0, 0}
        };

        for (int i = 2; i <= 9; i++) {
            res = min(res, 1 + solve(
                max(0, x - f[i][0]),
                max(0, y - f[i][1]),
                max(0, z - f[i][2]),
                max(0, w - f[i][3])
            ));
        }

        return res;
    }

    string build(int x, int y, int z, int w, int len) {
        if (solve(x, y, z, w) > len)
            return "";

        string ans = "";

        while (len > 0) {
            for (int i = 1; i <= 9; i++) {
                int nx = x, ny = y, nz = z, nw = w;

                if (i == 2) nx--;
                if (i == 3) ny--;
                if (i == 4) nx -= 2;
                if (i == 5) nz--;
                if (i == 6) nx--, ny--;
                if (i == 7) nw--;
                if (i == 8) nx -= 3;
                if (i == 9) ny -= 2;

                nx = max(0, nx);
                ny = max(0, ny);
                nz = max(0, nz);
                nw = max(0, nw);

                if (solve(nx, ny, nz, nw) <= len - 1) {
                    ans += char('0' + i);
                    x = nx;
                    y = ny;
                    z = nz;
                    w = nw;
                    break;
                }
            }

            len--;
        }

        return ans;
    }

    string smallestNumber(string num, long long t) {
        a = b = c = d = 0;

        while (t % 2 == 0) a++, t /= 2;
        while (t % 3 == 0) b++, t /= 3;
        while (t % 5 == 0) c++, t /= 5;
        while (t % 7 == 0) d++, t /= 7;

        if (t > 1)
            return "-1";

        int sz = num.size();

        dp.assign((a + 1) * (b + 1) * (c + 1) * (d + 1), -1);

        int totalA = 0, totalB = 0;
        int totalC = 0, totalD = 0;
        int zeros = 0;

        for (char ch : num) {
            int x = ch - '0';

            if (x == 0) {
                zeros++;
                continue;
            }

            while (x % 2 == 0) totalA++, x /= 2;
            while (x % 3 == 0) totalB++, x /= 3;
            while (x % 5 == 0) totalC++, x /= 5;
            while (x % 7 == 0) totalD++, x /= 7;
        }

        if (zeros == 0 &&
            totalA >= a && totalB >= b &&
            totalC >= c && totalD >= d)
            return num;

        for (int i = sz - 1; i >= 0; i--) {
            int x = num[i] - '0';

            if (x == 0) {
                zeros--;
            } else {
                while (x % 2 == 0) totalA--, x /= 2;
                while (x % 3 == 0) totalB--, x /= 3;
                while (x % 5 == 0) totalC--, x /= 5;
                while (x % 7 == 0) totalD--, x /= 7;
            }

            if (zeros > 0)
                continue;

            for (int j = max(1, num[i] - '0' + 1); j <= 9; j++) {
                int v = j;

                int p = 0, q = 0, r = 0, s = 0;

                while (v % 2 == 0) p++, v /= 2;
                while (v % 3 == 0) q++, v /= 3;
                while (v % 5 == 0) r++, v /= 5;
                while (v % 7 == 0) s++, v /= 7;

                int needA = max(0, a - totalA - p);
                int needB = max(0, b - totalB - q);
                int needC = max(0, c - totalC - r);
                int needD = max(0, d - totalD - s);

                string suffix = build(
                    needA, needB, needC, needD, sz - i - 1
                );

                if (!suffix.empty() || i == sz - 1) {
                    if (solve(needA, needB, needC, needD) <= sz - i - 1) {
                        return num.substr(0, i) +
                               char('0' + j) + suffix;
                    }
                }
            }
        }

        int len = max(sz + 1, solve(a, b, c, d));

        return build(a, b, c, d, len);
    }
};