char* longestPalindrome(char* s) {
    if (s == NULL || s[0] == '\0') {
        return s;
    }

    int n = 0;
    while (s[n] != '\0') {
        n++;
    }

    int bestStart = 0;
    int bestLen = 1;

    for (int center = 0; center < n; center++) {
        // Odd-length palindromes (single-character center)
        int left = center;
        int right = center;
        while (left >= 0 && right < n && s[left] == s[right]) {
            int len = right - left + 1;
            if (len > bestLen) {
                bestStart = left;
                bestLen = len;
            }
            left--;
            right++;
        }

        // Even-length palindromes (two-character center)
        left = center;
        right = center + 1;
        while (left >= 0 && right < n && s[left] == s[right]) {
            int len = right - left + 1;
            if (len > bestLen) {
                bestStart = left;
                bestLen = len;
            }
            left--;
            right++;
        }
    }

    char* ans = malloc((size_t)bestLen + 1);
    for (int i = 0; i < bestLen; i++) {
        ans[i] = s[bestStart + i];
    }
    ans[bestLen] = '\0';

    return ans;
}
