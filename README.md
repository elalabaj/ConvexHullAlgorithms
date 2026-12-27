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
```

Datasets are written to `data/a.in`, `data/b.in`, `data/c.in`, and `data/d.in`.

## Build and run

```bash
make build
make run ALGO=graham DATA=data/a.in
make run ALGO=jarvis DATA=data/a.in
make run ALGO=monotone-chain DATA=data/a.in
make run ALGO=quick-hull DATA=data/a.in
```

## Create an animation

```bash
make animate ALGO=graham DATA=data/a.in
make animate ALGO=jarvis DATA=data/a.in
make animate ALGO=monotone-chain DATA=data/a.in
```

Animations are saved in `output/gifs/`. Algorithm traces are saved in `output/traces/`.

## Shared code

Common point, step, geometry, input, and trace functions are in `include/convex_hull.hpp`.
