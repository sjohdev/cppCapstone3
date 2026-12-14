cmake_minimum_required(VERSION 4.1.1)
project(myapp)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(myapp 
    main.cpp
    module1_impl.cpp
)
target_sources(myapp
    PUBLIC
        FILE_SET CXX_MODULES 
        FILES
            module1.cppm
)

include(CTest)
find_package(GTest REQUIRED)
add_executable(unit_tests 
    tests/module1_utest.cpp
    module1_impl.cpp
)
#if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(myapp PRIVATE --coverage -O0)
    target_link_options(myapp PRIVATE --coverage)
    
    target_compile_options(unit_tests PRIVATE --coverage -O0)
    target_link_options(unit_tests PRIVATE --coverage)
#endif()

target_sources(unit_tests
    PUBLIC
        FILE_SET CXX_MODULES 
        FILES
            module1.cppm
)
target_link_libraries(unit_tests
    GTest::gtest_main    
)
include(GoogleTest)
gtest_discover_tests(unit_tests)

