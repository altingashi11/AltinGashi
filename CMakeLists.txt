cmake_minimum_required(VERSION 3.14)
project(stoku_demo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Shtoje këto rreshta te CMakeLists.txt i projektit tuaj ---
add_library(stoku src/stoku.cpp)
target_include_directories(stoku PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

enable_testing()
add_executable(test_stoku tests/test_stoku.cpp)
target_link_libraries(test_stoku PRIVATE stoku)
add_test(NAME test_stoku COMMAND test_stoku)
