CXX = g++
CXXFLAGS = -std=c++17 -Wall

SRC = src/main.cpp src/code_analyzer.cpp
OUT = code_analyzer

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
