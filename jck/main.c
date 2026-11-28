#include "defs.h"
#include <errno.h>
#include <string.h>
#define  extern_
#include "data.h"
#undef extern_
#include "decl.h"

#include <stdio.h>
#include <stdlib.h>


static void init() {
    Line = 1;
    Putback = '\n';
}

static void usage(char* prog) {
    fprintf(stderr, "Usage : %s <filename>", prog);
    exit(1);
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        usage(argv[0]);
    }

    init();

    if ( (Infile = fopen(argv[1], "r")) == NULL ) {
        fprintf(stderr, "[ERROR] Unable to open %s: %s\n", argv[1], strerror(errno));
        exit(1);
    };
    ASTnode *n;
    
    scan(&Token);
    n = binexpr(0);
    printf("-> %d\n", interpretAST(n));
    exit(0);
}
