# Makefile for Cab App System

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Source files
SOURCES = graph.cpp router.cpp user.cpp driver.cpp passenger.cpp user_manager.cpp booking_system.cpp main_app.cpp
OBJECTS = $(SOURCES:.cpp=.o)

# Target executables
TEST_TARGET = cab_app_test
MAIN_TARGET = cab_app

# Default target
all: $(MAIN_TARGET) $(TEST_TARGET)

# Compile the main application
$(MAIN_TARGET): graph.o router.o user.o driver.o passenger.o user_manager.o booking_system.o main_app.o
	$(CXX) $(CXXFLAGS) -o $(MAIN_TARGET) $^

# Compile the test program
$(TEST_TARGET): graph.o router.o user.o driver.o passenger.o test_system.o
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $^

# Compile individual object files
graph.o: graph.cpp graph.h
	$(CXX) $(CXXFLAGS) -c graph.cpp

router.o: router.cpp router.h graph.h
	$(CXX) $(CXXFLAGS) -c router.cpp

user.o: user.cpp user.h
	$(CXX) $(CXXFLAGS) -c user.cpp

driver.o: driver.cpp driver.h user.h
	$(CXX) $(CXXFLAGS) -c driver.cpp

passenger.o: passenger.cpp passenger.h user.h
	$(CXX) $(CXXFLAGS) -c passenger.cpp

user_manager.o: user_manager.cpp user_manager.h driver.h passenger.h
	$(CXX) $(CXXFLAGS) -c user_manager.cpp

booking_system.o: booking_system.cpp booking_system.h user_manager.h router.h
	$(CXX) $(CXXFLAGS) -c booking_system.cpp

main_app.o: main_app.cpp graph.h router.h user_manager.h booking_system.h
	$(CXX) $(CXXFLAGS) -c main_app.cpp

test_system.o: test_system.cpp graph.h router.h user.h driver.h passenger.h
	$(CXX) $(CXXFLAGS) -c test_system.cpp

# Clean build files
clean:
	rm -f $(OBJECTS) $(MAIN_TARGET) $(TEST_TARGET)

# Run the main application
run: $(MAIN_TARGET)
	./$(MAIN_TARGET)

# Run the test program
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Install dependencies (if needed)
install:
	@echo "No external dependencies required for this project."

# Help target
help:
	@echo "Available targets:"
	@echo "  all     - Build both main app and test program"
	@echo "  run     - Build and run the main cab app"
	@echo "  test    - Build and run the test program"
	@echo "  clean   - Remove build files"
	@echo "  install - Install dependencies (none required)"
	@echo "  help    - Show this help message"

.PHONY: all clean run test install help 