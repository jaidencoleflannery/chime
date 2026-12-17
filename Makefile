all: build/main

build/main: $(shell find src -name '*.[ch]')
	mkdir -p build
	clang -Isrc ./src/main.c ./src/services/input_scanner/input_scanner.c ./src/services/project_handler/project_handler.c ./src/shared/packages/files/files.c ./src/shared/packages/read_line/read_line.c -o ./build/main

run: build/main
	./build/main

