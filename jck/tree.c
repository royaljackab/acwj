#include "defs.h"

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Build and return generic AST node
 * ERROR and exit(1) for malloc fails 
 *
 * @param op Node type / operation
 * @param left Left child
 * @param right Right child
 * @param intvalue Integer value (for A_INTLIT)
 * @return ASTnode* 
 */
ASTnode *mkastnode(ASTop op, ASTnode *left, ASTnode *right, int intvalue) {
    
    ASTnode *n = malloc(sizeof(ASTnode));
    if (n == NULL) {
        fprintf(stderr, "[ERROR] Unable to malloc in mkastnode()\n");
        exit(1);
    }

    n->op = op;
    n->left = left;
    n->right = right;
    n->intvalue = intvalue;

    return n;
}

/**
 * @brief Build and return AST leaf node ie without children
 * 
 * @param op Node type / operation
 * @param intvalue Integer value (for A_INTLIT)
 * @return ASTnode* 
 */
ASTnode *mkastleaf(ASTop op, int intvalue) {
    return mkastnode(op, NULL, NULL, intvalue);
}

/**
 * @brief Build and return AST unary node ie with only child (left)
 * 
 * @param op Node type / operation
 * @param left Left child
 * @param intvalue Integer value (for A_INTLIT)
 * @return ASTnode* 
 */
ASTnode *mkastunary(ASTop op, ASTnode *left, int intvalue) {
    return mkastnode(op, left, NULL, intvalue);
}