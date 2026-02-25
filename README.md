# Beckhoff ADS (Linux) - Build & System Installation Guide

First of all, clone the official ADS repository but do not follow the build steps that they explain.

```shell
git clone https://github.com/Beckhoff/ADS.git
cd ADS
```
Create a build directory inside ADS folder:

```shell
mkdir build
cd build
```

Inside the build folder, create a `CMakeLists.txt` file which includes:

```shell
cmake_minimum_required(VERSION 3.10)
project(AdsLibFull)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Collect all core + standalone source files
file(GLOB_RECURSE ALL_SRC
    ../AdsLib/*.cpp
    ../AdsLib/standalone/*.cpp
)

# Exclude Windows/TwinCAT-specific sources
list(FILTER ALL_SRC EXCLUDE REGEX ".*/TwinCAT/.*")
list(FILTER ALL_SRC EXCLUDE REGEX ".*/bhf/WindowsQuirks.*")

# Create static library
add_library(AdsLibFull STATIC ${ALL_SRC})

# Include directories
target_include_directories(AdsLibFull PUBLIC
    ../AdsLib
    ../AdsLib/standalone
)

# Required definition for Linux build
target_compile_definitions(AdsLibFull PUBLIC CONFIG_DEFAULT_LOGLEVEL=0)
```

Note that we exclude windows related features in `CMakeLists.txt` file. 

Inside the build directory:
```shell
cmake .
make
```
This produces `libAdsLibFull.a`. To install system-wide:
```shell
sudo cp libAdsLibFull.a /usr/local/lib/
sudo cp -r ../AdsLib /usr/local/include/
sudo ldconfig
```
Now we can use `/usr/local/lib/libAdsLibFull.a` for libraries and `/usr/local/include/AdsLib` for headers in our project's `CMakeLists.txt` file. This poject's `CMakeLists.txt` file is an example usage.

**IMPORTANT!**

Do not forget following the IP and AmsNetID configurations on original ADS repository.