PROG=parser

$(PROG): main.c scan.c interp.c expr.c tree.c
	cc -o $(PROG) -g main.c scan.c interp.c expr.c tree.c

clean:
	rm -rf $(PROG) *.o