#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Page {
    char url[51];
    struct Page *prev;
    struct Page *next;
};

struct Page *current = NULL;

int main() {
    int q;
    scanf("%d", &q);
    
    char cmd[20];
    char url[51];
    
    for (int i = 0; i < q; i++) {
        scanf("%s", cmd);
        
        if (strcmp(cmd, "VISIT") == 0) {
            scanf("%s", url);
            
            if (current != NULL) {
                struct Page *walker = (*current).next;
                while (walker != NULL) {
                    struct Page *temp = (*walker).next;
                    free(walker);
                    walker = temp;
                }
                (*current).next = NULL;
            }
            
            struct Page *p = (struct Page *)malloc(sizeof(struct Page));
            strcpy((*p).url, url);
            (*p).prev = current;
            (*p).next = NULL;
            
            if (current != NULL) {
                (*current).next = p;
            }
            current = p;
            
        } else if (strcmp(cmd, "BACK") == 0) {
            if (current == NULL) {
                printf("NO BACK\n");
            } else if ((*current).prev == NULL) {
                printf("NO BACK\n");
            } else {
                current = (*current).prev;
                printf("%s\n", (*current).url);
            }
            
        } else if (strcmp(cmd, "FORWARD") == 0) {
            if (current == NULL) {
                printf("NO FORWARD\n");
            } else if ((*current).next == NULL) {
                printf("NO FORWARD\n");
            } else {
                current = (*current).next;
                printf("%s\n", (*current).url);
            }
            
        } else if (strcmp(cmd, "CURRENT") == 0) {
            if (current == NULL) {
                printf("NONE\n");
            } else {
                printf("%s\n", (*current).url);
            }
        }
    }
    
    if (current != NULL) {
        while ((*current).prev != NULL) {
            current = (*current).prev;
        }
        
        while (current != NULL) {
            struct Page *temp = (*current).next;
            free(current);
            current = temp;
        }
    }
    
    return 0;
}
