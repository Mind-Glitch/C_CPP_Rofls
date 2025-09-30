@ECHO OFF
cmake -S . -B build --preset clang-with-ninja
cmake --build build