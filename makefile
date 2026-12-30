TARGET = friesfetch
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	g++ $(SRC) -o $(TARGET)

run:$(SRC)
	g++ $(SRC) -o $(TARGET)
	./$(TARGET)
