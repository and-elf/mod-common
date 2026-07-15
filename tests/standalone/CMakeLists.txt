#
# Standalone, fast TDD build for the mod-common header-only shared code.
# Builds ONLY the header set + GoogleTest -- no worldserver, no game lib. Configure + build in
# seconds:
#
#   cmake -S tests/standalone -B build/standalone
#   cmake --build build/standalone && ctest --test-dir build/standalone --output-on-failure
#
cmake_minimum_required(VERSION 3.16)
project(mod_common_tests CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Match the googletest version AzerothCore pins (src/cmake/googletest-download.cmake).
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

set(COMMON_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../..)
set(SRC_DIR ${COMMON_ROOT}/src)
set(TESTS_DIR ${COMMON_ROOT}/tests)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS ${TESTS_DIR}/*.cpp)

add_executable(common_tests ${TEST_SOURCES})
# Consumers include the shared headers as "branding/common/<name>.h"; expose the src root so the same
# include path works here as it does inside the full AzerothCore build.
target_include_directories(common_tests PRIVATE ${SRC_DIR})
target_link_libraries(common_tests PRIVATE gtest_main)

# -Werror-adjacent warnings to mirror CI; the shared headers must compile clean.
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(common_tests PRIVATE -Wall -Wextra)
endif()

enable_testing()
include(GoogleTest)
gtest_discover_tests(common_tests)
