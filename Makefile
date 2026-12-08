CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall
BIN      := bin
TARGETS  := task1_2 task3 task4 benchmark

all: $(TARGETS:%=$(BIN)/%)

$(BIN):
	mkdir -p $(BIN)

$(BIN)/task1_2: src/task1_2_fib_f7_f21.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) -o $@ $<
$(BIN)/task3: src/task3_fib_f123.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) -o $@ $<
$(BIN)/task4: src/task4_fib_n.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) -o $@ $<
$(BIN)/benchmark: src/benchmark.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) -o $@ $<

run: all
	./$(BIN)/task1_2
	./$(BIN)/task3
	echo 123 | ./$(BIN)/task4

clean:
	rm -rf $(BIN)
