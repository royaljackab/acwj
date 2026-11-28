#include "defs.h"
#include "data.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Return the position of character c in string s
 * 
 * @param s string
 * @param c character
 * @return int index of c in string s (start 0), -1 if not found
 */
static int chrpos(char *s, int c) {
    char *p;

    p = strchr(s, c);
    return (p ? p-s : -1);
}

/**
 * @brief Put back an unwanted character
 * 
 * @param c unwanted character
 */
static void putback(int c) {
    Putback = c;
}

/**
 * @brief Get next character from input file
 * 
 * @return int character
 */
static int next() {
    int c;

    if (Putback) {
        c = Putback;
        Putback = 0;
        return c;
    }

    c = fgetc(Infile);
    if ('\n' == c) {
        Line++;
    }
    return c;
}

/**
 * @brief Skip past input we don't want i.e. whitespaces, newlines...
 * 
 * @return int First character to deal with
 */
static int skip() {
    int c;

    c = next();
    while (c==' ' || c=='\t' || c=='\n' || c=='\r' || c=='\f') {
        c = next();
    }
    return c;
}

/**
 * @brief Scan and return an integer literal value
 * 
 * @param c 
 * @return int 
 */
static int scanint(int c) {
    int k, val = 0;

    while ((k = chrpos("0123456789", c)) >= 0) {
        val = val*10 + k;
        c = next();
    }

    putback(c);
    return val;
}

/**
 * @brief Scan and return next token found in input
 * If token enrecognised, ERROR and exit 1
 * 
 * @param t token
 * @return int 1 if token valid, 0 if no tokens left
 */
int scan(token *t) {
    int c;

    // Skip whitespaces
    c = skip();
    switch (c) {
        case EOF:
            t->token = T_EOF;
            return 0;
        case '+':
            t->token = T_PLUS; break;
        case '-':
            t->token = T_MINUS; break;
        case '*':
            t->token = T_STAR; break;
        case '/':
            t->token = T_SLASH; break;
        default:
            if (isdigit(c)) {
                t->token = T_INTLIT;
                t->intvalue = scanint(c);
                break;
            }

            printf("[ERROR] line %d: Unrecognised character %c\n", Line, c);
            exit(1);
    }

    return 1;
}