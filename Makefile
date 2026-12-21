CXX := clang++
CXXFLAGS := -std=c++20 -O0 -g 
TARGET = tick 
SRC = tick.cpp 

.PHONY: all
all:
	${CXX} ${CXXFLAGS} ${SRC} -o ${TARGET} 
