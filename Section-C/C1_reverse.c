#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node { 
    int data; 
    struct Node *next; 
} Node;

Node *reverse_list(Node *head) {
    Node *prev = NULL;
    Node *curr = head;
    Node *next = NULL;
    
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}


int main() {
    
    return 0;
}
