

# How To Compile & Run
The following are steps on how to do so. Please note that I am developing this on Linux (Arch) and am prioritising Linux compatibility.

## On Windows

1. Install Visual Studio Code
2. Open the project in Visual Studio Code
3. In the terminal, run:
    ```
    mkdir build
    cd build
    cmake -G "Visual Studio 17 2022" ..
    cmake --build . --config Release
    ```
4. This will create the executable under `build/Release/main.exe`.

## Linux
This is an example on Arch Linux.

1. Run `sudo pacman -S cmake glfw mesa` to install dependencies.
2. To build run this:
	```
    cmake -S . -B build && cmake --build build
	```
3. Run with `./build/main`.

## MacOS

1. Open a terminal and run the following:
    ```
    brew install glfw cmake
    mkdir build
    cd build
    cmake .. && cmake --build .
    ```
2. To run: `./main`.

## Linux -> Windows
This is to compile for windows from linux, Arch example.

1. cd into the project
2. Install dependencies by running: `sudo pacman -S mingw-w64-gcc mingw-w64-glfw`.
3. Create a windows build directory:
    ```
    mkdir build-windows
    cd build-windows
    ```
4. Use MinGW toolchain:
    ```
    cmake .. \
      -DCMAKE_SYSTEM_NAME=Windows \
      -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc \
      -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++
    ```
5. Compile: `cmake --build .`.
6. This will give you main.exe.

## Compilation Notes
If you have files in src to compile, add its directory to CMakeLists under add_executable.

Change the name of the output by changing the project name in CMakeLists.

