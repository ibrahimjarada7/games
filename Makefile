PYTHON ?= python3

.PHONY: all test clean
all:
	$(MAKE) -C dice-game
	$(MAKE) -C menu-cart

test: all
	$(PYTHON) -m unittest discover -s tests -v

clean:
	$(MAKE) -C dice-game clean
	$(MAKE) -C menu-cart clean
