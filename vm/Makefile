CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Isrc
LDFLAGS = 
BUILD_DIR = dist
OBJ_DIR = $(BUILD_DIR)/obj
SRC_DIR = src

# Obsługa flagi DEBUGGER
# Wywołanie: make DEBUGGER=1
ifeq ($(DEBUGGER), 1)
	CXXFLAGS += -DDEBUGGER
	LDFLAGS += -lncurses
endif

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
TARGET = $(BUILD_DIR)/flex-vm

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
