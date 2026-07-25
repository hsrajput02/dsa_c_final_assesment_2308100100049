#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    char input[200];
    fgets(input, 200, stdin);
    
    char op_stack[200];
    int op_top = -1;
    char postfix[200][200];
    int post_count = 0;
    
    char *token = strtok(input, " \n");
    while (token != NULL) {
        int is_num = 0;
        if (isdigit(token[0])) {
            is_num = 1;
        }
        if (token[0] == '-' && isdigit(token[1])) {
            is_num = 1;
        }
        
        if (is_num == 1) {
            strcpy(postfix[post_count], token);
            post_count++;
        } else if (token[0] == '(') {
            op_top++;
            op_stack[op_top] = token[0];
        } else if (token[0] == ')') {
            while (op_top != -1 && op_stack[op_top] != '(') {
                postfix[post_count][0] = op_stack[op_top];
                postfix[post_count][1] = '\0';
                op_top--;
                post_count++;
            }
            if (op_top == -1) {
                printf("ERROR: UNBALANCED\n");
                return 0;
            }
            op_top--; 
        } else {
            while (op_top != -1 && op_stack[op_top] != '(') {
                char top_op = op_stack[op_top];
                char curr_op = token[0];
                int top_prec = 0;
                int curr_prec = 0;
                
                if (top_op == '+' || top_op == '-') top_prec = 1;
                if (top_op == '*' || top_op == '/') top_prec = 2;
                if (curr_op == '+' || curr_op == '-') curr_prec = 1;
                if (curr_op == '*' || curr_op == '/') curr_prec = 2;
                
                if (top_prec >= curr_prec) {
                    postfix[post_count][0] = op_stack[op_top];
                    postfix[post_count][1] = '\0';
                    op_top--;
                    post_count++;
                } else {
                    break;
                }
            }
            op_top++;
            op_stack[op_top] = token[0];
        }
        token = strtok(NULL, " \n");
    }
    
    while (op_top != -1) {
        if (op_stack[op_top] == '(') {
            printf("ERROR: UNBALANCED\n");
            return 0;
        }
        postfix[post_count][0] = op_stack[op_top];
        postfix[post_count][1] = '\0';
        op_top--;
        post_count++;
    }
    
    int eval_stack[200];
    int eval_top = -1;
    
    for (int i = 0; i < post_count; i++) {
        int is_num = 0;
        if (isdigit(postfix[i][0])) {
            is_num = 1;
        }
        if (postfix[i][0] == '-' && isdigit(postfix[i][1])) {
            is_num = 1;
        }
        
        if (is_num == 1) {
            eval_top++;
            eval_stack[eval_top] = atoi(postfix[i]);
        } else {
            if (eval_top < 1) {
                printf("ERROR: INVALID EXPRESSION\n");
                exit(0);
            }
            int b = eval_stack[eval_top];
            eval_top--;
            int a = eval_stack[eval_top];
            eval_top--;
            
            char op = postfix[i][0];
            if (op == '/' && b == 0) {
                printf("ERROR: DIV BY ZERO\n");
                exit(0);
            }
            
            int res = 0;
            if (op == '+') {
                res = a + b;
            } else if (op == '-') {
                res = a - b;
            } else if (op == '*') {
                res = a * b;
            } else if (op == '/') {
                res = a / b;
            }
            
            eval_top++;
            eval_stack[eval_top] = res;
        }
    }
    
    printf("%d\n", eval_stack[eval_top]);
    return 0;
}
