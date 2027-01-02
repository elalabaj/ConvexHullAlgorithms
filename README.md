# Convex Hull Algorithms

This project generates point datasets, runs convex hull algorithms, and creates animations of their execution.

## Requirements

- C++17 compiler
- Python 3
- NumPy
- Matplotlib

```bash
python3 -m pip install numpy matplotlib
```

## Generate points

```bash
python3 gen.py
python3 gen.py --count 1000
python3 gen.py --seed 42
python3 gen.py --count 1000 --seed 42 --no-draw
```

Generator options:

| Option | Description |
| --- | --- |
| `-n`, `--count` | Number of points in datasets A-C. Default: `100`. |
| `-s`, `--seed` | Seed for reproducible random generation. Default: no fixed seed. |
| `--no-draw` | Skip generating PNG previews. |
| `-h`, `--help` | Display generator help. |

Datasets are written to:

- `data/a.in`: uniform random points
- `data/b.in`: points on a circle
- `data/c.in`: points on a rectangle boundary
- `data/d.in`: square, axis, and diagonal points
- `data/example.in`: small uniform example for animations

## Renderer options

```bash
python3 src/animation/renderer.py \
  --points data/example.in \
  --steps output/traces/graham.json \
  --output output/gifs/graham.gif
```

| Option | Description |
| --- | --- |
| `--points` | Input dataset file. Default: `data/a.in`. |
| `--steps` | JSON trace file. Default: `output/traces/jarvis.json`. |
| `--output` | Destination GIF. Default: `output/gifs/jarvis.gif`. |

## Build and run

Registered algorithms:

| Algorithm | Makefile name |
| --- | --- |
| Graham Scan | `graham` |
| Jarvis March | `jarvis` |
| Monotone Chain | `monotone-chain` |
| Quick Hull | `quick-hull` |
| Chan's Algorithm | `chan` |
| Incremental Convex Hull | `incremental` |
| Divide and Conquer | `divide-and-conquer` |

```bash
make build
make run ALGO=graham DATA=data/example.in
make run ALGO=jarvis DATA=data/example.in
make run ALGO=monotone-chain DATA=data/example.in
make run ALGO=quick-hull DATA=data/example.in
make run ALGO=chan DATA=data/example.in
make run ALGO=incremental DATA=data/example.in
make run ALGO=divide-and-conquer DATA=data/example.in
```

## Create an animation

```bash
make animate ALGO=graham DATA=data/example.in
make animate ALGO=jarvis DATA=data/example.in
make animate ALGO=monotone-chain DATA=data/example.in
make animate ALGO=quick-hull DATA=data/example.in
make animate ALGO=chan DATA=data/example.in
make animate ALGO=incremental DATA=data/example.in
make animate ALGO=divide-and-conquer DATA=data/example.in
```

Animations are saved in `output/gifs/`. Algorithm traces are saved in `output/traces/`.

## Benchmarks

Build benchmark binaries with tracing disabled:

```bash
make benchmark-build
```

Benchmark binaries are written to `output/benchmark-bin/`. They do not construct animation steps or write JSON traces.

Run the default matrix:

```bash
python3 benchmarks/run_benchmarks.py
```

The default run uses:

- All seven algorithms
- A/B/C/D datasets
- Sizes `100`, `250`, and `500`
- 5 repetitions per case
- 60-second timeout per run
- Seed `12345`
- Output `benchmarks/results/benchmarks.csv`

Run a smaller test:

```bash
python3 benchmarks/run_benchmarks.py \
  --algorithms graham,monotone-chain,divide-and-conquer \
  --datasets a,b,c,d \
  --sizes 100,250 \
  --repetitions 3 \
  --timeout 20 \
  --output /tmp/test-benchmarks.csv
```

Run one algorithm on one dataset:

```bash
python3 benchmarks/run_benchmarks.py \
  --algorithms divide-and-conquer \
  --datasets a \
  --sizes 100,250,500 \
  --repetitions 5 \
  --timeout 60 \
  --output /tmp/dc-a.csv
```

Run the complexity-aware larger matrix:

```bash
python3 benchmarks/run_benchmarks.py --large
```

The `--large` matrix includes shared sizes `100`, `250`, and `500`, then adds `1000`, `5000`, `10000`, `50000`, `100000`, and `500000` for fast algorithms/datasets. Divide-and-conquer now uses linear tangent search and is included in the fast larger-size tier.

Jarvis B remains capped at `1000` because every circle point is a hull vertex, making it `O(n²)`. QuickHull B remains capped at `1000` because circle datasets can trigger worst-case behavior. Incremental remains at `1000/5000` for A/C/D and `1000` for B.

If a run times out, the harness records `error=timeout` and stops larger sizes for that algorithm/dataset. It continues with other algorithm/dataset combinations.

Run custom larger sizes:

```bash
python3 benchmarks/run_benchmarks.py \
  --algorithms graham,monotone-chain,chan \
  --datasets a,b,c,d \
  --sizes 1000,5000,10000,50000,100000,500000 \
  --repetitions 3 \
  --timeout 60 \
  --output /tmp/fast-large.csv
```

Harness options:

| Option | Description |
| --- | --- |
| `--algorithms` | Comma-separated algorithm names. |
| `--datasets` | Comma-separated datasets: `a,b,c,d`. |
| `--sizes` | Comma-separated exact point counts. |
| `--large` | Use the complexity-aware larger-size matrix. |
| `--repetitions` | Measured runs per case. Default: `5`. |
| `--timeout` | Hard timeout in seconds per run. Default: `60`. |
| `--seed` | Base random seed. Default: `12345`. |
| `--output` | CSV destination. Default: `benchmarks/results/benchmarks.csv`. |

CSV columns:

- `algorithm`
- `dataset`
- `n`
- `seed`
- `repetitions`
- `median_seconds`
- `min_seconds`
- `max_seconds`
- `correct`
- `error`

The harness generates exact-size A/B/C/D datasets in memory, runs each benchmark binary, validates the returned hull against a monotone-chain reference, records median/min/max runtime, and writes CSV results.

## Example animations

### Graham Scan

![Graham Scan example](output/gifs/graham.gif)

### Jarvis March

![Jarvis March example](output/gifs/jarvis.gif)

### Monotone Chain

![Monotone Chain example](output/gifs/monotone-chain.gif)

### Quick Hull

![Quick Hull example](output/gifs/quick-hull.gif)

### Chan's Algorithm

![Chan's Algorithm example](output/gifs/chan.gif)

### Incremental Convex Hull

![Incremental Convex Hull example](output/gifs/incremental.gif)

### Divide and Conquer

![Divide and Conquer example](output/gifs/divide-and-conquer.gif)

## Shared code

Common point, step, geometry, input, and trace functions are in `include/convex_hull.hpp`.
