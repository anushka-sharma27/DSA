#include <limits.h>
#include <stdbool.h>

int divide(int dividend, int divisor) {
    /* Handle the only 32-bit signed overflow case: -2^31 divided by -1 */
    if (dividend == INT_MIN && divisor == -1) {
        return INT_MAX;
    }

    bool isNegative = (dividend < 0) ^ (divisor < 0);
    int negDividend = (dividend > 0) ? -dividend : dividend;
    int negDivisor = (divisor > 0) ? -divisor : divisor;

    int negQuotient = 0;
    int halfIntMin = -1073741824; /* -2^30, half of INT_MIN */

    while (negDividend <= negDivisor) {
        int currentDivisor = negDivisor;
        int negMultiple = -1;

        while (currentDivisor >= halfIntMin && negDividend <= currentDivisor + currentDivisor) {
            currentDivisor += currentDivisor;
            negMultiple += negMultiple;
        }

        negDividend -= currentDivisor;
        negQuotient += negMultiple;
    }

    return isNegative ? negQuotient : -negQuotient;
}
