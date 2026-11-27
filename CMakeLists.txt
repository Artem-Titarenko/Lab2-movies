cmake_minimum_required(VERSION 3.16)
project(lab02_movies LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(ENABLE_SANITIZERS)
        add_compile_options(-fsanitize=address,undefined
                            -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    endif()
elseif(MSVC)
    add_compile_options(/W4 /utf-8)
endif()

add_library(movie src/movie.cpp)
target_include_directories(movie PUBLIC src)
add_executable(movie_demo src/main.cpp)
target_link_libraries(movie_demo PRIVATE movie)

include(CTest)
if(BUILD_TESTING)
    add_executable(movie_tests tests/movie_test.cpp)
    target_include_directories(movie_tests SYSTEM PRIVATE third_party)
    target_link_libraries(movie_tests PRIVATE movie)
    foreach(case RANGE 1 18)
        add_test(NAME movie_${case}
                 COMMAND movie_tests --test-case=case_${case})
    endforeach()
endif()
