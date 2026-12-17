build:
	mkdir build && cd build && cmake .. && cmake --build .

delete:
	@rm -rf build

run:
	cd build && ./main

doc:
	doxygen Doxyfile