CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic

SOURCES = Main.cpp Aventurier.cpp Case.cpp CaseFactory.cpp Donjon.cpp
HEADERS = Aventurier.hpp Case.hpp CaseFactory.hpp Donjon.hpp

.PHONY: all clean

all: dungeon

dungeon: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

clean:
	rm -f dungeon dungeon.exe
