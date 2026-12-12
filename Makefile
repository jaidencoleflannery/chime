all: build/main

build/main: src/main.c
	mkdir -p build
	clang ./src/main.c ./src/services/input_scanner/input_scanner.c -o ./build/main

run: build/main
	./build/main

