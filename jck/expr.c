#include "defs.h"
#include "data.h"
#include "decl.h"

#include <stdio.h>
#include <stdlib.h>

static int OpPrec[] = {0, 10, 10, 20, 20, 0};

ASTop arithop(tokentype tok) {
    switch (tok) {
        case T_PLUS:
            return A_ADD;
        case T_MINUS:
            return A_SUBTRACT;
        case T_STAR:
            return A_MULTIPLY;
        case T_SLASH:
            return A_DIVIDE;
        case T_INTLIT:
            return A_INTLIT;
        default:
            fprintf(stderr, "[ERROR] : Unknown token on line %d\n", Line);
            exit(1);
    }
}

static int op_precedence(tokentype tok) {
    int prec = OpPrec[tok];
    if (prec == 0) {
        fprintf(stderr, "[ERROR]: syntax error on line %d, token %d\n",Line,tok);
        exit(1);
    }
    return prec;
}

/**
 * @brief Parse a primary factor and return
 * an AST node representing it
 * 
 * @return ASTnode* 
 */
ASTnode *primary() {
    ASTnode *n;

    switch (Token.token) {
        case T_INTLIT:
            n = mkastleaf(A_INTLIT, Token.intvalue);
            scan(&Token);
            return n;
        default:
            fprintf(stderr, "[ERROR] Syntax error on line %d\n", Line);
            exit(1);
    }
}

/**
 * @brief Return an AST tree whose root is a binary operator
 * 
 * @return ASTnode* 
 */
ASTnode *binexpr(int ptp) {
    ASTnode *n, *left, *right;
    tokentype tok;

    left = primary();

    tok = Token.token;
    while (op_precedence(tok) > ptp) {
        scan(&Token);
        right = binexpr(op_precedence(tok));
        left = mkastnode(arithop(tok), left, right, 0);
        tok = Token.token;
        if (tok == T_EOF) {
            return left;
        }
    }

    return left;
}