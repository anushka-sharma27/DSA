#include <stdbool.h>

bool isPalindrome(int x) {
    // Negative numbers and non-zero numbers ending in 0 cannot be palindromes
    if (x < 0 || (x % 10 == 0 && x != 0)) {
        return false;
    }

    int revertedHalf = 0;
    while (x > revertedHalf) {
        revertedHalf = revertedHalf * 10 + x % 10;
        x /= 10;
    }

    // Even length: x == revertedHalf (e.g., 1221 -> x = 12, revertedHalf = 12)
    // Odd length:  x == revertedHalf / 10 (e.g., 121 -> x = 1, revertedHalf = 12)
    return x == revertedHalf || x == revertedHalf / 10;
}
