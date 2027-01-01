struct ListNode* reverseKGroup(struct ListNode* head, int k) {
    struct ListNode dummy;
    dummy.next = head;

    struct ListNode* groupPrev = &dummy;

    while (1) {
        // Find the kth node
        struct ListNode* kth = groupPrev;

        for (int i = 0; i < k; i++) {
            kth = kth->next;

            if (kth == NULL)
                return dummy.next;
        }

        struct ListNode* groupNext = kth->next;

        // Reverse the k nodes
        struct ListNode* prev = groupNext;
        struct ListNode* curr = groupPrev->next;

        while (curr != groupNext) {
            struct ListNode* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }

        // Connect reversed group
        struct ListNode* temp = groupPrev->next;
        groupPrev->next = kth;
        groupPrev = temp;
    }
}
