CXX := g++
CXXFLAGS := -std=c++17 -O2
PYTHON := python3

DATA := data/a.in
ALGO := graham

.PHONY: generate generate-no-draw build run animate help

generate:
	$(PYTHON) gen.py

generate-no-draw:
	$(PYTHON) gen.py --no-draw

build:
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) algorithms/graham/graham.cpp -o output/bin/graham
	$(CXX) $(CXXFLAGS) algorithms/jarvis/jarvis.cpp -o output/bin/jarvis

output/bin/graham: algorithms/graham/graham.cpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/bin/jarvis: algorithms/jarvis/jarvis.cpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

run: output/bin/$(ALGO)
	./output/bin/$(ALGO) < $(DATA)

animate: output/bin/$(ALGO)
	./output/bin/$(ALGO) < $(DATA)
	$(PYTHON) src/animation/renderer.py \
		--points $(DATA) \
		--steps output/traces/$(ALGO).json \
		--output output/gifs/$(ALGO).gif

help:
	@echo "Targets:"
	@echo "  make generate                 Generate point datasets and previews"
	@echo "  make generate-no-draw         Generate point datasets only"
	@echo "  make build                    Compile both algorithms"
	@echo "  make run ALGO=graham DATA=data/a.in"
	@echo "  make animate ALGO=jarvis DATA=data/a.in"
