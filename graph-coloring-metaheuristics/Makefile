CXX      = g++
CXXFLAGS = -O2 -std=c++17 -Wall

BIN = bin

all: $(BIN)/bso $(BIN)/dfs $(BIN)/bso_gridsearch

$(BIN):
	mkdir -p $(BIN)

$(BIN)/bso: src/bso.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN)/dfs: src/dfs.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN)/bso_gridsearch: src/bso_gridsearch.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf $(BIN) *.log *.csv

.PHONY: all clean
