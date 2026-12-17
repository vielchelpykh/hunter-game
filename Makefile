build:
	@mkdir build && cd build && cmake .. && cmake --build .

buildWithTests:
	@mkdir build && cd build && cmake .. -DBUILD_TESTS=ON && cmake --build .

delete:
	@rm -rf build

createDoxyfile:
	@doxygen -g Doxyfile

buildDoc:
	@mkdir doc && cd doc && doxygen ../Doxyfile

deleteDoc:
	@rm -rf doc

runGame:
	@cd build && ./Game

runRoomsTests:
	@cd build && ./RoomsTests

runCreaturesTests:
	@cd build && ./CreaturesTests

runTreeTests:
	@cd build && ./TreeTests

runRoomsGeneratorTests:
	@cd build && ./RoomsGeneratorTests

runUtilsTests:
	@cd build && ./UtilsTests

runAllTests:
	@cd build && ./RoomsTests && ./CreaturesTests && ./TreeTests && ./RoomsGeneratorTests && ./UtilsTests