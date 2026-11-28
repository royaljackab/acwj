#include "defs.h"
#include "data.h"
#include "decl.h"

#include <stdio.h>
#include <stdlib.h>

static char ASTopSymbols[] = { '+', '-', '*', '/'};

/**
 * @brief Given an AST, interpret and return final value
 * 
 * @param n AST root
 * @return int 
 */
int interpretAST(ASTnode *n) {
    int leftval, rightval;

    if (n->left)
        leftval = interpretAST(n->left);
    if (n->right)
        rightval = interpretAST(n->right);

    if (n->op != A_INTLIT) {
        printf("Doing %d %c %d\n", leftval, ASTopSymbols[n->op], rightval);
    }

    switch (n->op) {
        case A_INTLIT:
            return n->intvalue;
        case A_DIVIDE:
            if (rightval == 0) {
                fprintf(stderr, "[ERROR] Division by 0 on line %d\n", Line);
                exit(1);
            }
            return leftval / rightval;
        case A_ADD:
            return leftval + rightval;
        case A_MULTIPLY:
            return leftval * rightval;
        case A_SUBTRACT:
            return leftval - rightval;
        default:
            fprintf(stderr, "[ERROR] Unknown AST operator on line %d\n", Line);
            exit(1);
    }
}