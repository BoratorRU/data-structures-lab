cmake_minimum_required(VERSION 3.14)
project(DataStructuresLab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Автоматически скачиваем GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0
)

# Чтобы на Windows не было конфликта библиотек времени выполнения
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# 1. Твоя основная программа
add_executable(app main.cpp structures.h)

# 2. Проект с тестами
enable_testing()
add_executable(run_tests tests.cpp structures.h)
target_link_libraries(run_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
