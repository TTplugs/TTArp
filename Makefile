CXX ?= g++
CC ?= gcc
CXXFLAGS ?= -O3 -fPIC -std=c++17 -Wall -Wextra -Wpedantic -fno-exceptions -fno-rtti -fvisibility=hidden -Iinclude
LDFLAGS ?= -shared

SRC = src/TTArp.cpp src/TTArpEngine.cpp
BUILD = build
BUNDLE = dist/TTArp.lv2

.PHONY: all test arm64 clean validate

all: $(BUNDLE)/TTArp.so

$(BUILD):
	@mkdir -p $(BUILD)

$(BUNDLE):
	@mkdir -p $(BUNDLE)

$(BUILD)/TTArp.o: src/TTArp.cpp src/TTArpEngine.h include/lv2/core/lv2.h include/lv2/atom/atom.h include/lv2/atom/util.h include/lv2/midi/midi.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/TTArpEngine.o: src/TTArpEngine.cpp src/TTArpEngine.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUNDLE)/TTArp.so: $(BUILD)/TTArp.o $(BUILD)/TTArpEngine.o | $(BUNDLE)
	$(CXX) $(LDFLAGS) $^ -o $@
	cp manifest.ttl TTArp.ttl $(BUNDLE)/

arm64:
	$(MAKE) CXX=aarch64-linux-gnu-g++ CXXFLAGS="$(CXXFLAGS) -march=armv8-a" all

test: tests/test_engine.cpp src/TTArpEngine.cpp src/TTArpEngine.h
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -I. tests/test_engine.cpp src/TTArpEngine.cpp -o $(BUILD)/test_engine
	$(BUILD)/test_engine

validate: all
	@python3 tests/validate_ttl.py

clean:
	rm -rf $(BUILD) $(BUNDLE)
