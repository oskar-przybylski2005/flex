PREFIX ?= /usr/local
BIN_DIR = $(PREFIX)/bin

.PHONY: all frontend backend vm run test clean install

all: frontend backend vm

frontend:
	cd frontend && cabal build

backend:
	$(MAKE) -C backend

vm:
	$(MAKE) -C vm

test:
	cd frontend && cabal test --enable-tests

# Meta-target to prepare binaries for installation
build-toolchain: all
	mkdir -p bin
	cp frontend/dist-newstyle/build/x86_64-linux/ghc-9.14.1/flex-compiler-0.1.0.0/x/flex-compiler/build/flex-compiler/flex-compiler bin/flex-frontend
	cp backend/dist/flex-compiler bin/flex-backend-internal
	cp vm/dist/flex-vm bin/fxvm
	cp fxc_wrapper.sh bin/fxc
	chmod +x bin/fxc

install:
	@if [ ! -d "bin" ]; then \
		echo "Error: Binaries not found in ./bin. Run 'make build-toolchain' first as a regular user."; \
		exit 1; \
	fi
	@echo "Installing to $(BIN_DIR)..."
	mkdir -p $(BIN_DIR)
	cp bin/flex-frontend $(BIN_DIR)/
	cp bin/flex-backend-internal $(BIN_DIR)/
	cp bin/fxvm $(BIN_DIR)/
	cp bin/fxc $(BIN_DIR)/
	@echo "Installation complete. You can now use 'fxc' and 'fxvm'."

run: all
	./bin/fxc test.fx
	./bin/fxvm out.bfx

run_x86: build-toolchain
	@# Usage: make run_x86 FILE=test.fx
	@if [ -z "$(FILE)" ]; then echo "Please specify a file: make run_x86 FILE=simple.fx"; exit 1; fi
	@./bin/flex-frontend $(FILE) > /dev/null
	@BASENAME=$$(basename $(FILE) .fx); \
	JSON_FILE="ast_$${BASENAME}_fx.json"; \
	./bin/flex-backend-internal --x86 $$JSON_FILE; \
	rm $$JSON_FILE
	nasm -f elf64 out.asm -o out.o
	gcc -no-pie out.o -o out
	@echo "Running ./out..."
	@./out; echo "Program exited with code: $$?"

clean:
	cd frontend && cabal clean
	$(MAKE) -C backend clean
	$(MAKE) -C vm clean
	rm -rf bin
	rm -f out.bfx
