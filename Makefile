CXX := c++
CXXFLAGS := -std=c++11 -Wall -Wextra -O2
INCLUDES := -Iexternal/perturb/include -Iexternal/perturb/original -Isrc

# Your own sources
SRC_SOURCES := $(wildcard src/*.cpp)

# perturb's own sources it needs compiled alongside yours
PERTURB_SOURCES := \
	external/perturb/src/perturb.cpp \
	external/perturb/src/sgp4.cpp \
	external/perturb/src/tle.cpp \
	external/perturb/original/SGP4.cpp

SOURCES := $(SRC_SOURCES) $(PERTURB_SOURCES)
OBJECTS := $(SOURCES:.cpp=.o)

TARGET := build/scratch

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

TEST_SOURCES := tests/test_look_angles.cpp src/look_angles.cpp $(PERTURB_SOURCES)
TEST_OBJECTS := $(TEST_SOURCES:.cpp=.o)
TEST_TARGET := build/test_look_angles

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJECTS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(TEST_OBJECTS) -o $(TEST_TARGET)

.PHONY: all clean test