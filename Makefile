CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude
SRCS     = src/main.cpp src/core/file_store.cpp src/core/input.cpp \
           src/core/rule_engine.cpp src/core/auth.cpp \
           src/ui/farmer_menu.cpp src/ui/expert_menu.cpp \
           src/ui/admin_menu.cpp src/ui/demo_menu.cpp
HEADERS  = $(wildcard include/dsa/*.hpp include/core/*.hpp include/ui/*.hpp)

advisor: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o advisor

run: advisor
	./advisor

tests: tests/tests.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/tests.cpp -o tests

test: tests
	./tests

clean:
	rm -f advisor advisor.exe tests tests.exe

.PHONY: run test clean
