#pragma once

#include "defs.h"

// scan.c
int scan(token *t);

// tree.c
ASTnode *mkastnode(ASTop op, ASTnode *left, ASTnode *right, int intvalue);
ASTnode *mkastleaf(ASTop op, int intvalue);
ASTnode *mkastunary(ASTop op, ASTnode *left, int intvalue);

// expr.c
ASTnode *primary();
ASTnode *binexpr(int ptp);
ASTop arithop(tokentype tok);

// expr2.c
struct ASTnode *additive_expr();
struct ASTnode *multiplicative_expr();


// interp.c
int interpretAST(ASTnode *n);