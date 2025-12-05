cmake_minimum_required(VERSION 3.10)
project(laba6)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная программа
add_executable(laba6
    src/main.cpp
    src/npc.cpp
    src/npc_factory.cpp
)

target_include_directories(laba6 PRIVATE include)

find_package(GTest)
if(GTest_FOUND)
    enable_testing()
    
    add_executable(test_dungeon
        tests/test_dungeon.cpp
        src/npc.cpp
        src/npc_factory.cpp
    )
    
    target_include_directories(test_dungeon PRIVATE include)
    target_link_libraries(test_dungeon GTest::gtest GTest::gtest_main)
    
    add_test(NAME dungeon_tests COMMAND test_dungeon)
endif()