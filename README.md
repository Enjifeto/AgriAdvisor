# AgriAdvisor

Build and run from this folder:

    g++ -std=c++17 -Iinclude src/main.cpp src/core/file_store.cpp src/core/input.cpp src/core/rule_engine.cpp src/core/auth.cpp src/ui/farmer_menu.cpp src/ui/expert_menu.cpp src/ui/admin_menu.cpp src/ui/demo_menu.cpp -o advisor
    advisor.exe      (Linux/macOS: ./advisor)

Tests:

    g++ -std=c++17 -Iinclude tests/tests.cpp -o tests
