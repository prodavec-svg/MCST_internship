#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef enum { T_VAR, T_AND, T_OR, T_NOT, T_LPAREN, T_RPAREN, T_EOF, T_ERR } TokenType;

const char* p;      
TokenType curr_tok;
char curr_var;

bool vars_present[26] = {false};

void next_tok() {
    while (isspace(*p)) p++;
    
    if (*p == '\0') { curr_tok = T_EOF; return; }
    if (*p == '(') { p++; curr_tok = T_LPAREN; return; }
    if (*p == ')') { p++; curr_tok = T_RPAREN; return; }
    
    if (strncmp(p, "AND", 3) == 0 && (isspace(p[3]) || p[3] == '(' || p[3] == '\0')) {
        p += 3; curr_tok = T_AND; return;
    }
    if (strncmp(p, "OR", 2) == 0 && (isspace(p[2]) || p[2] == '(' || p[2] == '\0')) {
        p += 2; curr_tok = T_OR; return;
    }
    if (strncmp(p, "NOT", 3) == 0 && (isspace(p[3]) || p[3] == '(' || p[3] == '\0')) {
        p += 3; curr_tok = T_NOT; return;
    }
    
    if (*p >= 'A' && *p <= 'Z') {
        curr_var = *p;
        p++;
        curr_tok = T_VAR;
        return;
    }
    
    curr_tok = T_ERR;
}

typedef enum { N_VAR, N_AND, N_OR, N_NOT } NodeType;

typedef struct Node {
    NodeType type;
    char var;
    struct Node* left;
    struct Node* right;
} Node;

Node* expr();
Node* term();
Node* factor();

Node* factor() {
    if (curr_tok == T_NOT) {
        next_tok();
        Node* node = malloc(sizeof(Node));
        node->type = N_NOT;
        node->left = factor();
        node->right = NULL;
        return node;
    } else if (curr_tok == T_LPAREN) {
        next_tok();
        Node* node = expr();
        if (curr_tok != T_RPAREN) {
            fprintf(stderr, "Syntax Error: missing closing parenthesis\n");
            exit(EXIT_FAILURE);
        }
        next_tok();
        return node;
    } else if (curr_tok == T_VAR) {
        Node* node = malloc(sizeof(Node));
        node->type = N_VAR;
        node->var = curr_var;
        node->left = node->right = NULL;
        vars_present[curr_var - 'A'] = true;
        next_tok();
        return node;
    } else {
        fprintf(stderr, "Syntax Error: unexpected token\n");
        exit(EXIT_FAILURE);
    }
}

Node* term() {
    Node* node = factor();
    while (curr_tok == T_AND) {
        next_tok();
        Node* parent = malloc(sizeof(Node));
        parent->type = N_AND;
        parent->left = node;
        parent->right = factor();
        node = parent;
    }
    return node;
}

Node* expr() {
    Node* node = term();
    while (curr_tok == T_OR) {
        next_tok();
        Node* parent = malloc(sizeof(Node));
        parent->type = N_OR;
        parent->left = node;
        parent->right = term();
        node = parent;
    }
    return node;
}

bool eval(Node* node, bool vals[26]) {
    if (node->type == N_VAR) return vals[node->var - 'A'];
    if (node->type == N_NOT) return !eval(node->left, vals);
    if (node->type == N_AND) return eval(node->left, vals) && eval(node->right, vals);
    if (node->type == N_OR)  return eval(node->left, vals) || eval(node->right, vals);
    return false;
}

void free_tree(Node* node) {
    if (!node) return;
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

int main(void) {
    char* line = NULL;
    size_t len = 0;
    
    if (getline(&line, &len, stdin) == -1) {
        free(line);
        return EXIT_FAILURE;
    }

    line[strcspn(line, "\n")] = 0;

    p = line;
    next_tok();

    if (curr_tok == T_EOF) {
        free(line);
        return EXIT_FAILURE;
    }

    Node* root = expr();

    if (curr_tok != T_EOF) {
        fprintf(stderr, "Syntax Error: invalid expression format\n");
        free_tree(root);
        free(line);
        return EXIT_FAILURE;
    }

    char var_names[26];
    int num_vars = 0;
    for (int i = 0; i < 26; i++) {
        if (vars_present[i]) {
            var_names[num_vars++] = 'A' + i;
        }
    }

    for (int i = 0; i < num_vars; i++) {
        printf("%c ", var_names[i]);
    }
    printf("Result\n");

    int rows = 1 << num_vars;
    for (int i = 0; i < rows; i++) {
        bool vals[26] = {0};
        for (int v = 0; v < num_vars; v++) {
            bool bit = (i >> (num_vars - 1 - v)) & 1;
            vals[var_names[v] - 'A'] = bit;
            printf("%d ", bit);
        }
        
        printf("%d\n", eval(root, vals));
    }

    free_tree(root);
    free(line);
    return EXIT_SUCCESS;
}