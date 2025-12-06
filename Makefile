# Makefile | Group 9 | Makefile for ChocAn Data Processing System 

CC = g++ -g -Wall -Iinclude
SRC = ChocAn.cpp \
	src/ChocAnSystem.cpp \
	src/DataModels.cpp \
	src/TerminalDirector.cpp \
	src/AccountingManager.cpp \
	src/AuthManager.cpp \
	src/DirectoryManager.cpp \
	src/ServiceRecorder.cpp \
	src/ReportGenerator.cpp \

OBJ = $(SRC:.cpp=.o)
BIN = ChocAn
OUT = *.out

all: clean $(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN)

%.o: %.cpp
	$(CC) -c $< -o $@

clean:
	$(foreach STUFF,$(BIN) $(OBJ) $(OUT),if [ -e $(STUFF) ]; then rm -f $(STUFF); fi;)

.PHONY: all clean

# Unit test target
SRC_NO_MAIN = $(filter-out ChocAn.cpp, $(SRC))

# Discover all test files
TEST_SOURCES := $(wildcard tests/test_*.cpp)
TEST_BINS := $(patsubst tests/%.cpp, tests/%, $(TEST_SOURCES))

# Run all tests
test: $(TEST_BINS)
	@for bin in $(TEST_BINS); do echo "Running $$bin..."; ./$$bin; echo; done

# Compile each test file
tests/%: tests/%.cpp $(SRC_NO_MAIN)
	$(CC) $< $(SRC_NO_MAIN) -o $@
