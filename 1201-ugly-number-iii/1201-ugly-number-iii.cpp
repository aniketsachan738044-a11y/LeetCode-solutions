class Solution {
public:
    long long lcm(long long x, long long y) {
        return x / __gcd(x, y) * y;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        long long ab = lcm(A, B), bc = lcm(B, C), ac = lcm(A, C);
        long long abc = lcm(ab, C);

        long long lo = 1, hi = 2e9;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            long long cnt = mid / A + mid / B + mid / C
                          - mid / ab - mid / bc - mid / ac
                          + mid / abc;
            if (cnt >= n) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }
};