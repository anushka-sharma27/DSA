/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
typedef struct {
    int key;
    int val;
    int used;
} HashEntry;

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int tableSize = 20011;
    HashEntry* table = calloc(tableSize, sizeof(HashEntry));
    
    int* result = malloc(2 * sizeof(int));
    *returnSize = 2;

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        
        // Search for complement
        int idx = ((complement % tableSize) + tableSize) % tableSize;
        while (table[idx].used) {
            if (table[idx].key == complement) {
                result[0] = table[idx].val;
                result[1] = i;
                free(table);
                return result;
            }
            idx = (idx + 1) % tableSize;
        }

        // Insert current value and index
        idx = ((nums[i] % tableSize) + tableSize) % tableSize;
        while (table[idx].used) {
            idx = (idx + 1) % tableSize;
        }
        table[idx].key = nums[i];
        table[idx].val = i;
        table[idx].used = 1;
    }

    free(table);
    free(result);
    *returnSize = 0;
    return NULL;
}
