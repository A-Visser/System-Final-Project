jc: token.h jc.o token.o asm.o
	clang-15 -g3 -gdwarf-4 -Wall -o jc jc.c token.o asm.o

jc.o: token.h jc.c
	clang-15 -g3 -gdwarf-4 -Wall -c jc.c

token.o: token.c token.h
	clang-15 -g3 -gdwarf-4 -Wall -c token.c

asm.o: asm.c asm.h
	clang-15 -g3 -gdwarf-4 -Wall -c asm.c

clean:
	rm -f *.o disas *~ jc
