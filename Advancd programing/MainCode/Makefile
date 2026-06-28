CXX      = g++
CXXFLAGS = -std=c++11 -Wall -I include

TARGET = library

SRCS = src/main.cpp src/Book.cpp src/Member.cpp src/Library.cpp
OBJS = $(SRCS:src/%.cpp=build/%.o)

all: build $(TARGET)

build:
	mkdir -p build

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

build/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET)

run: all
	./$(TARGET)


# cd ".\Advancd programing\MainCode"
# dir
# g++ -std=c++17 -Iinclude src/main.cpp src/Book.cpp src/Member.cpp src/Library.cpp -o build/library.exe
# .\build\library.exe