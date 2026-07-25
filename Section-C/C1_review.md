## C1 Defect report
1. Line 4 , prev` is not initialized. , `curr->next = prev;` sets the first node's next pointer to garbage data.
2. Line 6 Loop condition `curr->next != NULL` is used.,The loop skips processing the last node in the list entirely.
3. line 12, return `head`., Returns the original head (which is now the tail of the list) instead of the new head (`prev`).