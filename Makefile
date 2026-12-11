CPP = g++
FLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = asset_register.exe

all: $(TARGET)

$(TARGET): main.cpp
	$(CPP) $(FLAGS) main.cpp -o $(TARGET)

clean:
	del /Q $(TARGET) assets.txt

