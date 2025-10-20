_GUI = $(if $(NOGUI),,-D GUI -Werror)
_DEBUG = $(if $(DEBUG),-D DEBUG,)
_OPT = $(if $(OPT),-O3 -flto,)
CC = gcc
CFLAGS = -g -std=c99 -Wall $(_OPT) $(_GUI) $(_DEBUG) -I./include
LDFLAGS = -lm

.PHONY: clean doc check-syntax compile-all launch-tests

# rule to generate the doxygen documentation
doc:
	doxygen conf/doxygen.conf

# rule to remove all .o files and all executables
clean:
	- rm -f *.o
	- find . -maxdepth 1 -executable -type f \( ! -name "Makefile" \) -delete

# compile rules
%.o: ./src/%.c
	$(CC) $(CFLAGS) -o $@ -c $^

%.o: ./tests/%.c
	$(CC) $(CFLAGS) -o $@ -c $^

# you should put all the .o files corresponding to your .c files as prerequisites of
# this rule (see examples)
# \ allows to go on the next line
check-syntax: app-generate-maze-bh.o app-generate-maze.o \
	heap.o loader.o map.o maze.o prim_bh.o prim.o test-find-neighbors.o \
	test-heap-complexity.o test-heap-correctness.o test-loader.o \
	test-prim-bh.o test-prim.o test-final-complexity test-binary

# put all the rules to build your applications and tests here (see examples)
app-generate-maze: app-generate-maze.o maze.o map.o loader.o prim.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

app-generate-maze-bh: app-generate-maze-bh.o maze.o map.o loader.o prim_bh.o heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

fibo-heap: fibo-heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

heap: heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

loader: loader.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	
map: map.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-maze: test-maze.o maze.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

maze: maze.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	
prim: prim.o map.o maze.o 
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	
prim-bh: prim-bh.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-find-neighbors: test-find-neighbors.o map.o loader.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-heap-complexity: test-heap-complexity.o heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-final-complexity: test-final-complexity.o heap.o prim_bh.o prim.o loader.o maze.o map.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-fibo-correctness: test-fibo-correctness.o fibo_heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-heap-correctness: test-heap-correctness.o heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-loader: test-loader.o map.o loader.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-binary: test-binary.o heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-prim: test-prim.o map.o loader.o prim.o maze.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-prim-bh: test-prim-bh.o map.o loader.o prim_bh.o maze.o heap.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# put all your applications and tests executables as prerequisite of this rule
# \ allows to go to the next line
compile-all: app-generate-maze-bh app-generate-maze\
	test-find-neighbors test-heap-complexity\
	test-heap-correctness test-loader test-prim test-prim-bh

# add all your test executables in the following variable. You should respect
# the order given in the project text
# \ allows to go to the next line
ALL_TESTS = test-find-neighbors test-prim\
    test-heap-correctness test-heap-complexity test-prim-bh 

launch-tests: $(ALL_TESTS)
	for x in $(ALL_TESTS); do ./$$x --all; done

# add all .c, .h and .txt files in repository
git-add-all-files:
	git add tests/*.c src/*.c include/*.h data/*.txt
