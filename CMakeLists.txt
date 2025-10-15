cmake_minimum_required(VERSION 3.20)

project(CygamePrototype
    LANGUAGES C
    VERSION 1.0.0
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(Python3 COMPONENTS Interpreter Development REQUIRED)

add_executable(CygamePrototype
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c"
)
set_target_properties(CygamePrototype PROPERTIES
    OUTPUT_NAME "CygamePrototype-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}"
    PREFIX ""
)
target_include_directories(CygamePrototype PRIVATE ${Python3_INCLUDE_DIRS})
target_link_libraries(CygamePrototype PRIVATE ${Python3_LIBRARIES})
target_compile_options(CygamePrototype PRIVATE -g3)