cmake_minimum_required(VERSION 3.10)
project(my_app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include system-wide AdsLib headers
include_directories(
    /usr/local/include          # core headers
    /usr/local/include/AdsLib/standalone
)

# Add executable
add_executable(my_app
    src/main.cpp
)

# Link AdsLibFull and pthread
target_link_libraries(my_app
    /usr/local/lib/libAdsLibFull.a
    pthread
)