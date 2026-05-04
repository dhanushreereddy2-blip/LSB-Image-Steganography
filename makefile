OBJ := $(patsubst %.c, %.o, $(wildcard *.c))
steganography.exe : $(OBJ)
	gcc -o $@ $^
clean:
	rm *.exe *.o