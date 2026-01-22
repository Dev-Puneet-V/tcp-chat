Compilation turns each .cpp file into machine-code object files (.o/.obj).

Linking combines those object files (and libraries) into one executable (.exe).

cmake -B build only reads CMakeLists.txt and generates build instructions.

cmake --build build runs those instructions, calling gcc to compile and link.

CMake plans the build; gcc actually builds the program.