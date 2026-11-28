#pragma once

// Tokens
typedef enum {
    T_EOF,
    T_PLUS, 
    T_MINUS, 
    T_STAR, 
    T_SLASH, 
    T_INTLIT
} tokentype;

// AST node types
typedef enum {
    A_ADD,
    A_SUBTRACT,
    A_MULTIPLY,
    A_DIVIDE,
    A_INTLIT
} ASTop;

// Token structure
typedef struct token {
    tokentype token;
    int intvalue; // Holds value for T_INTLIT
} token;

// AST structure
typedef struct ASTnode {
    ASTop op;
    struct ASTnode *left;
    struct ASTnode *right;
    int intvalue;
} ASTnode; 
