TARGET = friesfetch
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	g++ $(SRC) -o $(TARGET)

run:$(SRC)
	g++ $(SRC) -o $(TARGET)
	./$(TARGET)

install:$(SRC)
	mkdir -p ~/.local/bin
	cp friesfetch ~/.local/bin/
