@echo off
echo Building LowLatencyMatchingEngine...
if not exist build mkdir build
cd build
"C:\Program Files\CMake\bin\cmake.exe" .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
"C:\Program Files\CMake\bin\cmake.exe" --build . --config Release
echo Build complete.
cd ..
