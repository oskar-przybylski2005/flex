.PHONY: all frontend backend vm run test clean

all: frontend backend vm

frontend:
	cd frontend && cabal build

backend:
	$(MAKE) -C backend

vm:
	$(MAKE) -C vm

test:
	cd frontend && cabal test --enable-tests

run: all
	cd frontend && cabal run flex-compiler -- ../test.fx
	cat frontend/ast_test_fx.json | jq
	./backend/dist/flex-compiler frontend/ast_test_fx.json
	./vm/dist/flex-vm out.bfx

clean:
	cd frontend && cabal clean
	$(MAKE) -C backend clean
	$(MAKE) -C vm clean
	rm -f out.bfx
