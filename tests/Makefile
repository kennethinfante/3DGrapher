CXX      = g++
CC       = gcc
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Isrc
CFLAGS   = -std=c11 -Wall -Wextra -g -Isrc

BUILD    = tests/build
TARGET   = $(BUILD)/run_tests

.PHONY: test clean

test: $(TARGET)
	@./$(TARGET)

$(TARGET): $(BUILD)/math3d.o $(BUILD)/EVALD.o \
           $(BUILD)/test_main.o $(BUILD)/test_math3d.o $(BUILD)/test_evald.o \
           $(BUILD)/test_clip.o $(BUILD)/test_ftoa.o
	$(CXX) -o $@ $^ -lm

$(BUILD)/math3d.o: src/math3d.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/EVALD.o: src/EVALD.c | $(BUILD)
	$(CC) $(CFLAGS) -Wno-missing-field-initializers -c $< -o $@

$(BUILD)/%.o: tests/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -Itests -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)
