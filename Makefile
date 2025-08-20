CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = scat_cpp
SOURCES = main.cpp qualcomm_parser.cpp lte_log_parser.cpp diagcmd.cpp util.cpp fileio.cpp hdlc.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

# Simple fileio test executable
fileio_test: fileio.o hdlc.o util.o
	$(CXX) fileio.o hdlc.o util.o -o fileio_test

# Run with a sample file
run: $(TARGET)
	./$(TARGET) ../demo_output.pcap

# Test LTE parsing
test-lte: $(TARGET)
	./$(TARGET) dummy --test-lte

# Install (copy to parent directory)
install: $(TARGET)
	cp $(TARGET) ../$(TARGET)
