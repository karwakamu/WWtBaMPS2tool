CXX = g++
BIN_NAME = WWtBaMPS2tool
INCLUDES = -I include
CXXFLAGS = -std=c++11 -g
LDFLAGS =
CXX_EXT = cpp
SRC_PATH = source
BUILD_PATH = build
SOURCES = $(shell find $(SRC_PATH) -name '*.$(CXX_EXT)' | sort -k 1nr | cut -f2-)
OBJECTS = $(SOURCES:$(SRC_PATH)/%.$(CXX_EXT)=$(BUILD_PATH)/%.o)

$(BIN_NAME): $(OBJECTS)
	@rm -f $(BIN_NAME)
	$(CXX) $^ -o $@ $(LDFLAGS)

$(BUILD_PATH)/%.o: $(SRC_PATH)/%.$(CXX_EXT)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@rm -f $(BIN_NAME)
	@rm -f -r build