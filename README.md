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
