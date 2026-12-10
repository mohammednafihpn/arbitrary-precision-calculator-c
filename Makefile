SRC := $(wildcard *.c)
OBJ := $(patsubst %.c, %.o, $(SRC))

apc.out : $(OBJ)
		gcc -o $@ $^

clean:
		rm *.o apc.out