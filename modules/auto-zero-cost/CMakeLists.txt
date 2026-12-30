get_filename_component(MODULE_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

# 03_template_origin has no main(): its checks are static_asserts, so it is only
# compiled, never linked or run. 07_zero_cost_abstraction is a Google Benchmark
# program. The others are plain demos.
set(COMPILE_ONLY_BASENAME "03_template_origin")
set(BENCHMARK_BASENAME "07_zero_cost_abstraction")

file(GLOB SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

foreach(CPP_FILE ${SOURCE_FILES})
    get_filename_component(BASENAME ${CPP_FILE} NAME_WE)

    if(BASENAME STREQUAL BENCHMARK_BASENAME)
        continue()
    endif()

    set(TARGET_NAME "${MODULE_NAME}_${BASENAME}")

    if(BASENAME STREQUAL COMPILE_ONLY_BASENAME)
        add_library(${TARGET_NAME} OBJECT ${CPP_FILE})
        continue()
    endif()

    add_executable(${TARGET_NAME} ${CPP_FILE})
    add_demo_test(${TARGET_NAME})
endforeach()

# ------------------------------------------
# Benchmark
# ------------------------------------------
if(NOT CPP_MENTAL_MODELS_FETCH_DEPS)
    message(STATUS "${MODULE_NAME}: ${BENCHMARK_BASENAME} skipped (CPP_MENTAL_MODELS_FETCH_DEPS=OFF)")
    return()
endif()

# The flags below are spelled for GCC and Clang.
if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    message(STATUS "${MODULE_NAME}: ${BENCHMARK_BASENAME} skipped (needs GCC or Clang)")
    return()
endif()

# Same name and tag as in build-type, so FetchContent downloads Google Benchmark
# and adds it to the build only once, whichever module asks first.
include(FetchContent)

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "Disable benchmark tests" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "Disable benchmark install" FORCE)

FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG        v1.8.3
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(benchmark)

set(TARGET_NAME "${MODULE_NAME}_${BENCHMARK_BASENAME}")

add_executable(${TARGET_NAME} ${BENCHMARK_BASENAME}.cpp)
target_link_libraries(${TARGET_NAME} PRIVATE benchmark::benchmark)
target_compile_options(${TARGET_NAME} PRIVATE -O3 -march=native)
