#include <stdlib.h>
#include <string.h>

typedef struct {
    char* sorted;
    char* original;
} WordPair;

/* Comparator for sorting characters within a single string */
static int cmpChar(const void* a, const void* b) {
    return (*(const char*)a - *(const char*)b);
}

/* Comparator for sorting WordPairs by their canonical sorted string */
static int cmpWordPair(const void* a, const void* b) {
    return strcmp(((const WordPair*)a)->sorted, ((const WordPair*)b)->sorted);
}

char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    if (strsSize == 0) {
        *returnColumnSizes = NULL;
        return NULL;
    }

    /* 1. Create pairs of (sorted signature, original string) */
    WordPair* pairs = (WordPair*)malloc(strsSize * sizeof(WordPair));
    for (int i = 0; i < strsSize; i++) {
        int len = strlen(strs[i]);
        pairs[i].sorted = (char*)malloc((len + 1) * sizeof(char));
        strcpy(pairs[i].sorted, strs[i]);
        qsort(pairs[i].sorted, len, sizeof(char), cmpChar);
        pairs[i].original = strs[i];
    }

    /* 2. Sort all pairs by their sorted signature */
    qsort(pairs, strsSize, sizeof(WordPair), cmpWordPair);

    /* 3. Group adjacent pairs with identical signatures */
    char*** result = (char***)malloc(strsSize * sizeof(char**));
    *returnColumnSizes = (int*)malloc(strsSize * sizeof(int));

    int i = 0;
    while (i < strsSize) {
        int j = i + 1;
        while (j < strsSize && strcmp(pairs[i].sorted, pairs[j].sorted) == 0) {
            j++;
        }

        int groupSize = j - i;
        int groupIdx = *returnSize;

        result[groupIdx] = (char**)malloc(groupSize * sizeof(char*));
        (*returnColumnSizes)[groupIdx] = groupSize;

        for (int k = 0; k < groupSize; k++) {
            result[groupIdx][k] = pairs[i + k].original;
        }

        (*returnSize)++;
        i = j;
    }

    /* Free temporary sorted signature strings and pair array */
    for (int idx = 0; idx < strsSize; idx++) {
        free(pairs[idx].sorted);
    }
    free(pairs);

    return result;
}
