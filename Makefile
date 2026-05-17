.PHONY: all frontend_build backend_build vm_build run test clean

all: frontend_build backend_build vm_build

frontend_build:
	cd frontend && cabal build

test:
	cd frontend && cabal test --enable-tests

backend_build:
	$(MAKE) -C backend

vm_build:
	$(MAKE) -C vm

run: all
	cd frontend && cabal run flex-compiler -- ../test.fx
	cat frontend/ast_test_fx.json | jq
	# ./backend/dist/flex-compiler frontend/ast_test_fx.json
	# ./vm/dist/flex-vm out.bfx

clean:
	cd frontend && cabal clean
	$(MAKE) -C backend clean
	$(MAKE) -C vm clean
	rm -f out.bfx
