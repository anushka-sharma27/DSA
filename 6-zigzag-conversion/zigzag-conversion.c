#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int n = strlen(s);
    char* res = malloc((n + 1) * sizeof(char));
    
    if (numRows == 1 || numRows >= n) {
        strcpy(res, s);
        return res;
    }

    int idx = 0;
    int cycleLen = 2 * numRows - 2;

    for (int r = 0; r < numRows; r++) {
        for (int j = r; j < n; j += cycleLen) {
            // Vertical column character
            res[idx++] = s[j];
            
            // Diagonal character for middle rows
            int diag = j + cycleLen - 2 * r;
            if (r != 0 && r != numRows - 1 && diag < n) {
                res[idx++] = s[diag];
            }
        }
    }

    res[idx] = '\0';
    return res;
}

