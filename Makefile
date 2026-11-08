CC	  = clang
INC_PATHS = -I./raylib-5.5/src
LIB_PATHS = -L./raylib-5.5/src
LIBS	  = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
CFLAGS	  = -O2 -Wall -Wextra -pedantic

main: main.c
	$(CC) -o $@ $(INC_PATHS) $(LIB_PATHS) $^  $(CFLAGS) $(LIBS)

.PHONY: clean run
clean:
	rm main *.o

run:
	./main
