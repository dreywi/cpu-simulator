cmake_minimum_required(VERSION 3.14)
project(cpu_simulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

# Исходные файлы ядра
set(CORE_SOURCES
    src/config.cpp
    src/simulator.cpp
    src/cpu/alu.cpp
    src/cpu/instruction.cpp
    src/cpu/memory.cpp
    src/cpu/register_file.cpp
    src/pipeline/hazard_unit.cpp
    src/pipeline/pipeline.cpp
    src/loader/binary_loader.cpp
    src/stats/statistics.cpp
    src/cli/cli.cpp
)

# Статическая библиотека ядра
add_library(cpu_core STATIC ${CORE_SOURCES})
target_include_directories(cpu_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Исполняемый файл
add_executable(cpu_sim src/main.cpp)
target_link_libraries(cpu_sim PRIVATE cpu_core)

# Тесты
find_package(GTest QUIET)
if(GTest_FOUND)
    enable_testing()
    add_subdirectory(tests)
    message(STATUS "GTest найден — тесты подключены")
else()
    message(STATUS "GTest не найден — тесты пропущены")
endif()
