cmake_minimum_required(VERSION 3.16)
project(AgriAdvisor CXX)
set(CMAKE_CXX_STANDARD 17)
add_executable(advisor
    src/main.cpp
    src/core/file_store.cpp
    src/core/input.cpp
    src/core/rule_engine.cpp
    src/core/auth.cpp
    src/ui/farmer_menu.cpp
    src/ui/expert_menu.cpp
    src/ui/admin_menu.cpp
    src/ui/demo_menu.cpp)
target_include_directories(advisor PRIVATE include)
add_executable(tests tests/tests.cpp)
target_include_directories(tests PRIVATE include)
