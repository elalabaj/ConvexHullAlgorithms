CXX := g++
CXXFLAGS := -std=c++17 -O2
PYTHON := python3

DATA := data/a.in
ALGO := graham
ALGORITHMS := graham jarvis monotone-chain quick-hull chan incremental divide-and-conquer

.PHONY: generate generate-no-draw build benchmark-build run animate help

generate:
	$(PYTHON) gen.py

generate-no-draw:
	$(PYTHON) gen.py --no-draw

build:
	mkdir -p output/bin
	$(MAKE) $(addprefix output/bin/,$(ALGORITHMS))

benchmark-build:
	mkdir -p output/benchmark-bin
	$(MAKE) $(addprefix output/benchmark-bin/,$(ALGORITHMS)) CXXFLAGS="$(CXXFLAGS) -DBENCHMARK"

output/bin/graham: algorithms/graham/graham.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/bin/jarvis: algorithms/jarvis/jarvis.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/bin/monotone-chain: algorithms/monotone-chain/monotone-chain.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/bin/quick-hull: algorithms/quick-hull/quick-hull.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/bin/chan: algorithms/chan/chan.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/bin/incremental: algorithms/incremental/incremental.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/bin/divide-and-conquer: algorithms/divide-and-conquer/divide-and-conquer.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/benchmark-bin/graham: algorithms/graham/graham.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/benchmark-bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/benchmark-bin/jarvis: algorithms/jarvis/jarvis.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/benchmark-bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/benchmark-bin/monotone-chain: algorithms/monotone-chain/monotone-chain.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/benchmark-bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/benchmark-bin/quick-hull: algorithms/quick-hull/quick-hull.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/benchmark-bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/benchmark-bin/chan: algorithms/chan/chan.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/benchmark-bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/benchmark-bin/incremental: algorithms/incremental/incremental.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/benchmark-bin
	$(CXX) $(CXXFLAGS) $< -o $@

output/benchmark-bin/divide-and-conquer: algorithms/divide-and-conquer/divide-and-conquer.cpp include/convex_hull.hpp include/json.hpp
	mkdir -p output/benchmark-bin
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
	@echo "  make build                    Compile registered algorithms"
	@echo "  make run ALGO=graham DATA=data/a.in"
	@echo "  make animate ALGO=jarvis DATA=data/a.in"
