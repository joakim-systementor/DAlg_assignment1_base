CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude

PROGRAM = gateway.exe
TEST_PROGRAM = tests.exe
VG_TEST_PROGRAM = test_vg.exe

# TODO: Ändra testfil beroende på vilken VG-förbättring du har implementerat
VG_TEST_SOURCE = tests/test_vg_peek.cpp
# VG_TEST_SOURCE = tests/test_vg_overwritten_count.cpp

PROGRAM_SOURCES = \
	src/main.cpp \
	src/ring_buffer.cpp \
	src/event_simulator.cpp \
	src/display.cpp

TEST_SOURCES = \
	tests/test_ring_buffer.cpp \
	src/ring_buffer.cpp

.PHONY: all run test test_vg clean

all: $(PROGRAM)

$(PROGRAM): $(PROGRAM_SOURCES)
	$(CXX) $(CXXFLAGS) $(PROGRAM_SOURCES) -o $(PROGRAM)

$(TEST_PROGRAM): $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) -o $(TEST_PROGRAM)

run: $(PROGRAM)
	./$(PROGRAM)

test: $(TEST_PROGRAM)
	./$(TEST_PROGRAM)

test_vg:
	$(CXX) $(CXXFLAGS) $(VG_TEST_SOURCE) src/ring_buffer.cpp -o $(VG_TEST_PROGRAM)
	./$(VG_TEST_PROGRAM)

clean:
	rm -f $(PROGRAM) $(TEST_PROGRAM) $(VG_TEST_PROGRAM)
