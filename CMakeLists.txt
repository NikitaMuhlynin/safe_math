cmake_minimum_required(VERSION 3.20)

project(safe_math VERSION 1.0.0 LANGUAGES CXX)

add_library(safe_math INTERFACE)
add_library(safe_math::safe_math ALIAS safe_math)

target_include_directories(
    safe_math
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(safe_math INTERFACE cxx_std_20)

install(DIRECTORY include/ DESTINATION include)
install(TARGETS safe_math EXPORT safe_mathTargets)
install(EXPORT safe_mathTargets NAMESPACE safe_math:: 
        DESTINATION lib/cmake/safe_math)

enable_testing()

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG main
)

FetchContent_MakeAvailable(googletest)

add_executable(SafeMathTests
    tests/SafeMath_tests.cpp
)

target_link_libraries(SafeMathTests
    PRIVATE
        safe_math::safe_math
        gtest
        gtest_main
)

add_test(NAME SafeMathTests COMMAND SafeMathTests)