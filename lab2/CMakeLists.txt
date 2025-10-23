cmake_minimum_required(VERSION 3.10)
project(lab2)

# Установка стандарта C++
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включение тестов
enable_testing()

include_directories(include)


# Добавление исполняемого файла для тестов
add_executable(run_tests
    src/tests.cpp
    src/Hex.cpp
)

# Настройка Google Test
find_package(GTest REQUIRED)
target_link_libraries(run_tests GTest::GTest GTest::Main)

# Добавление тестов
add_test(NAME ValidationReplaceTests COMMAND run_tests)