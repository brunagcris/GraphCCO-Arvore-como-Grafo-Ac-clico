CXX = /mingw64/bin/g++.exe
CXXFLAGS = -std=c++17 -O2 -Iinclude -static-libgcc -static-libstdc++
SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)
BIN = bin/graphcco

all: $(BIN)

$(BIN): $(SRC)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $(BIN) $(SRC)

clean:
	rm -f $(BIN) src/*.o
