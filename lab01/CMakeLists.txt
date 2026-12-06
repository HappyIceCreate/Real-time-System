cmake_minimum_required(VERSION 3.20)
project(lab01 LANGUAGES CXX)

find_package(Threads REQUIRED)
add_executable(lab01_warmup warmup.cpp)
add_executable(lab01_factorial factorial.cpp)
add_executable(lab01_threads threads.cpp)
target_link_libraries(lab01_threads PRIVATE Threads::Threads)

set_target_properties(lab01_warmup PROPERTIES OUTPUT_NAME warmup)
set_target_properties(lab01_factorial PROPERTIES OUTPUT_NAME factorial)
set_target_properties(lab01_threads PROPERTIES OUTPUT_NAME factorial_threads)

foreach(target IN ITEMS lab01_warmup lab01_factorial lab01_threads)
    target_compile_features(${target} PRIVATE cxx_std_20)
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8 /W4)
    endif()
endforeach()
