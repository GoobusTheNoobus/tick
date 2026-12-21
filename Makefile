# Makefile commands:
# make               - builds a binary in build/tick 
# make clean         - nukes build directory 

# set variables 

CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -MMD -MP -O0 -g 
 
SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))

TARGET := tick 

# dependencies
DEP := $(OBJ:.o=.d)


.PHONY: all
all: build 


.PHONY: build 
build: build/$(TARGET)


build/$(TARGET): $(OBJ)
	$(CXX) $^ -o $@


build/%.o: src/%.cpp 
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@


.PHONY: clean 
clean:
	rm -rf build/


# include dependencies
-include $(DEP)



