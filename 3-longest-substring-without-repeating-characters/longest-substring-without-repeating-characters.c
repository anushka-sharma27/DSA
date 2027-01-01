int lengthOfLongestSubstring(char* s) {
    int lastSeen[256] = {0};
    int left = 0;
    int maxLen = 0;

    for (int right = 0; s[right] != '\0'; right++) {
        unsigned char c = (unsigned char)s[right];
        if (lastSeen[c] > left) {
            left = lastSeen[c];
        }
        lastSeen[c] = right + 1;

        int currLen = right - left + 1;
        if (currLen > maxLen) {
            maxLen = currLen;
        }
    }

    return maxLen;
}
