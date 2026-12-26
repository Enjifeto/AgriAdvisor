@echo off
cd /d "%~dp0"
if /i "%1"=="test" (
    echo Building and running tests...
    g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/tests.cpp -o tests.exe || exit /b 1
    tests.exe
    exit /b %errorlevel%
)
if not exist advisor.exe (
    echo Building AgriAdvisor ^(-O2^)...
    g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp src/core/file_store.cpp src/core/input.cpp src/core/rule_engine.cpp src/core/auth.cpp src/ui/farmer_menu.cpp src/ui/expert_menu.cpp src/ui/admin_menu.cpp src/ui/demo_menu.cpp -o advisor.exe || exit /b 1
)
advisor.exe
