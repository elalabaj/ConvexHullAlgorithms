#!/usr/bin/env python3

import argparse
import bisect
import csv
import json
import math
import random
import statistics
import subprocess
import time
from pathlib import Path


PROJECT_ROOT = Path(__file__).resolve().parents[1]
BENCHMARK_BIN_DIR = PROJECT_ROOT / "output/benchmark-bin"
RESULTS_DIR = PROJECT_ROOT / "benchmarks/results"

ALGORITHMS = [
    "graham",
    "jarvis",
    "monotone-chain",
    "quick-hull",
    "chan",
    "incremental",
    "divide-and-conquer",
]

DATASETS = ["a", "b", "c", "d"]
SHARED_SIZES = [100, 250, 500]
EXTENDED_SIZES = [1000, 5000, 10000, 50000, 100000, 500000]

LARGE_SIZES = {
    "graham": EXTENDED_SIZES,
    "jarvis": {
        "a": EXTENDED_SIZES,
        "b": [1000],
        "c": EXTENDED_SIZES,
        "d": EXTENDED_SIZES,
    },
    "monotone-chain": EXTENDED_SIZES,
    "quick-hull": {
        "a": EXTENDED_SIZES,
        "b": [1000],
        "c": EXTENDED_SIZES,
        "d": EXTENDED_SIZES,
    },
    "chan": EXTENDED_SIZES,
    "incremental": EXTENDED_SIZES,
    "divide-and-conquer": EXTENDED_SIZES,
}


def rectangle_point(rng):
    side = rng.randrange(4)
    if side == 0:
        return rng.uniform(-10, 10), -10.0
    if side == 1:
        return rng.uniform(-10, 10), 10.0
    if side == 2:
        return -10.0, rng.uniform(-10, 10)
    return 10.0, rng.uniform(-10, 10)


def generate_d(size, rng):
    points = [(0.0, 0.0), (0.0, 10.0), (10.0, 10.0), (10.0, 0.0)]
    remaining = size - len(points)
    for i in range(remaining):
        group = i % 4
        t = rng.uniform(0, 10)
        if group == 0:
            points.append((t, 0.0))
        elif group == 1:
            points.append((0.0, t))
        elif group == 2:
            points.append((t, t))
        else:
            points.append((t, 10.0 - t))
    return points


def generate_dataset(dataset, size, seed):
    rng = random.Random(seed)
    if dataset == "a":
        return [(rng.uniform(-100, 100), rng.uniform(-100, 100)) for _ in range(size)]
    if dataset == "b":
        angles = (rng.uniform(0, 2 * math.pi) for _ in range(size))
        return [(10 * math.cos(t), 10 * math.sin(t)) for t in angles]
    if dataset == "c":
        return [rectangle_point(rng) for _ in range(size)]
    if dataset == "d":
        return generate_d(size, rng)
    raise ValueError(dataset)


def dataset_text(points):
    return str(len(points)) + "\n" + "".join(
        f"{x:.17g} {y:.17g}\n" for x, y in points
    )


def reference_hull(points):
    points = sorted(set(points))
    if len(points) <= 1:
        return points
    if len(points) == 2:
        return points

    def cross(a, b, c):
        return ((b[0] - a[0]) * (c[1] - a[1])
                - (b[1] - a[1]) * (c[0] - a[0]))

    lower = []
    for point in points:
        while len(lower) >= 2 and cross(lower[-2], lower[-1], point) <= 0:
            lower.pop()
        lower.append(point)
    upper = []
    for point in reversed(points):
        while len(upper) >= 2 and cross(upper[-2], upper[-1], point) <= 0:
            upper.pop()
        upper.append(point)
    return lower[:-1] + upper[:-1]


def parse_hull(stdout):
    tokens = stdout.split()
    if not tokens:
        raise ValueError("empty output")
    count = int(tokens[0])
    if len(tokens) != 1 + 2 * count:
        raise ValueError("unexpected hull output shape")
    points = []
    for i in range(count):
        points.append((float(tokens[1 + 2 * i]), float(tokens[2 + 2 * i])))
    return points


def segment_distance(p, a, b):
    dx, dy = b[0] - a[0], b[1] - a[1]
    length = dx * dx + dy * dy
    t = 0.0
    if length > 0:
        t = max(0.0, min(1.0, ((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / length))
    return math.hypot(p[0] - a[0] - t * dx, p[1] - a[1] - t * dy)


def all_near_boundary(points, hull, tolerance):
    """Czy kazdy punkt lezy najwyzej `tolerance` od brzegu wypuklego `hull`."""
    if not hull:
        return not points
    cx = sum(p[0] for p in hull) / len(hull)
    cy = sum(p[1] for p in hull) / len(hull)

    def angle(p):
        return math.atan2(p[1] - cy, p[0] - cx)

    ring = sorted(hull, key=angle)
    angles = [angle(p) for p in ring]
    size = len(ring)
    for p in points:
        i = bisect.bisect_left(angles, angle(p))
        near = range(i - 3, i + 3) if size > 6 else range(size)
        if not any(
            segment_distance(p, ring[j % size], ring[(j + 1) % size]) <= tolerance
            for j in near
        ):
            return False
    return True


def validate_hull(output, reference, tolerance=1e-4):
    # Nie porownujemy liczby wierzcholkow: przy prawie wspolliniowych punktach
    # zalezy ona od EPSILON i kolejnosci dzialan w algorytmie.
    return (all_near_boundary(output, reference, tolerance)
            and all_near_boundary(reference, reference_hull(output), tolerance))


def sizes_for(algorithm, dataset, large):
    if not large:
        return SHARED_SIZES
    sizes = LARGE_SIZES[algorithm]
    if isinstance(sizes, dict):
        sizes = sizes.get(dataset, [])
    return sorted(set(SHARED_SIZES + sizes))


def run_case(binary, data, timeout):
    start = time.perf_counter()
    try:
        result = subprocess.run(
            [str(binary)],
            input=data,
            text=True,
            capture_output=True,
            timeout=timeout,
            check=False,
        )
    except subprocess.TimeoutExpired:
        return None, time.perf_counter() - start, "timeout"

    elapsed = time.perf_counter() - start
    if result.returncode != 0:
        return None, elapsed, f"exit-{result.returncode}"
    return result.stdout, elapsed, None


def benchmark(algorithm, dataset, size, repetitions, timeout, seed):
    binary = BENCHMARK_BIN_DIR / algorithm
    if not binary.exists():
        raise FileNotFoundError(f"missing benchmark binary: {binary}")

    points = generate_dataset(dataset, size, seed)
    data = dataset_text(points)
    reference = reference_hull(points)
    times = []
    errors = []

    for _ in range(repetitions):
        stdout, elapsed, error = run_case(binary, data, timeout)
        if error:
            errors.append(error)
            break
        try:
            output = parse_hull(stdout)
        except ValueError as exc:
            errors.append(str(exc))
            break
        if not validate_hull(output, reference):
            errors.append("incorrect-hull")
            break
        times.append(elapsed)

    if errors:
        return {
            "algorithm": algorithm,
            "dataset": dataset,
            "n": size,
            "seed": seed,
            "repetitions": len(times),
            "median_seconds": "",
            "min_seconds": "",
            "max_seconds": "",
            "correct": False,
            "error": errors[0],
        }
    return {
        "algorithm": algorithm,
        "dataset": dataset,
        "n": size,
        "seed": seed,
        "repetitions": len(times),
        "median_seconds": statistics.median(times),
        "min_seconds": min(times),
        "max_seconds": max(times),
        "correct": True,
        "error": "",
    }


def write_csv(rows, output_path):
    fieldnames = [
        "algorithm",
        "dataset",
        "n",
        "seed",
        "repetitions",
        "median_seconds",
        "min_seconds",
        "max_seconds",
        "correct",
        "error",
    ]
    with output_path.open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description="Run convex-hull benchmarks.")
    parser.add_argument("--algorithms", default=",".join(ALGORITHMS))
    parser.add_argument("--datasets", default=",".join(DATASETS))
    parser.add_argument("--sizes", default=",".join(map(str, SHARED_SIZES)))
    parser.add_argument("--large", action="store_true")
    parser.add_argument("--repetitions", type=int, default=5)
    parser.add_argument("--timeout", type=float, default=60)
    parser.add_argument("--seed", type=int, default=12345)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()

    algorithms = [x.strip() for x in args.algorithms.split(",") if x.strip()]
    datasets = [x.strip() for x in args.datasets.split(",") if x.strip()]
    requested_sizes = [int(x) for x in args.sizes.split(",") if x.strip()]
    if args.large:
        requested_sizes = []
    output_path = args.output or RESULTS_DIR / "benchmarks.csv"
    output_path = output_path if output_path.is_absolute() else PROJECT_ROOT / output_path
    output_path.parent.mkdir(parents=True, exist_ok=True)

    rows = []
    for algorithm in algorithms:
        if algorithm not in ALGORITHMS:
            raise ValueError(f"unknown algorithm: {algorithm}")
        for dataset in datasets:
            if dataset not in DATASETS:
                raise ValueError(f"unknown dataset: {dataset}")
            sizes = requested_sizes or sizes_for(algorithm, dataset, args.large)
            for size in sizes:
                seed = args.seed + size * 100 + DATASETS.index(dataset) * 10
                row = benchmark(
                    algorithm,
                    dataset,
                    size,
                    args.repetitions,
                    args.timeout,
                    seed,
                )
                rows.append(row)
                print(
                    algorithm,
                    dataset,
                    size,
                    row["median_seconds"] if row["correct"] else row["error"],
                )
                if row["error"] == "timeout":
                    print(
                        "timeout;",
                        algorithm,
                        dataset,
                        "stopping larger sizes for this dataset",
                    )
                    break

    write_csv(rows, output_path)
    print(f"Saved: {output_path}")


if __name__ == "__main__":
    main()