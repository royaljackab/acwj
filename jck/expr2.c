#include "defs.h"
#include "data.h"
#include "decl.h"


/**
 * @brief Return as AST tree whose root is a '+' or '-' binop
 * 
 * @return struct ASTnode* 
 */
struct ASTnode *additive_expr() {
    struct ASTnode *left, *right;
    tokentype tokentype;

    left = multiplicative_expr();

    tokentype = Token.token;
    if (tokentype == T_EOF) {
        return left;
    }

    while (tokentype != T_EOF) {
        scan(&Token);
        right = multiplicative_expr();
        left = mkastnode(arithop(tokentype), left, right, 0);

        tokentype = Token.token;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
    }
    return left;
}

struct ASTnode *multiplicative_expr() {
    struct ASTnode *left, *right;
    tokentype tokentype;


    left = primary();

    tokentype = Token.token;
    if (tokentype == T_EOF || (tokentype != T_STAR && tokentype != T_SLASH) ) {
        return left;
    }

    scan(&Token);
    right = multiplicative_expr();
    return mkastnode(arithop(tokentype), left, right, 0);
}