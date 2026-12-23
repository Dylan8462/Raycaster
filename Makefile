P := $(HOME)/Documents/projects/raycaster

.PHONY: all r rm

all:
	cmake -S $(P) -B $(P)/build
	cmake --build $(P)/build

r: all
	$(P)/build/raycaster &

rm:
	rm -rf $(P)/build
