# ──────────────────────────────────────────────────────────────
# AITAS – AI-Powered Terminal Automation System
# Makefile
# ──────────────────────────────────────────────────────────────

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET   := aitas
SRCS     := main.cpp parser.cpp command_mapper.cpp executor.cpp
OBJS     := $(SRCS:.cpp=.o)

# Default target
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Convenience: build and run
run: $(TARGET)
	./$(TARGET)

# Remove build artefacts
clean:
	rm -f $(OBJS) $(TARGET)

# Phony targets
.PHONY: all clean run
