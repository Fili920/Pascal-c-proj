
OBJS=scanner.o parser.o ast.o symtab.o code.o trans.o main.o mips.o typecheck.o
INTERM=scanner.c parser.c parser.h
PROGRAM=./compiler
CFLAGS=-g -Wall

all: $(PROGRAM)

scanner.c: scanner.flex parser.h
	flex -o scanner.c scanner.flex

parser.c parser.h: parser.bison
	bison --defines=parser.h -o parser.c parser.bison

$(PROGRAM): $(OBJS)
	$(CC) -o $(PROGRAM) $(OBJS)
clean:
	rm -f $(PROGRAM) $(OBJS) $(INTERM)

