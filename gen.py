import random
import math
import argparse
from pathlib import Path


PROJECT_ROOT = Path(__file__).resolve().parent

def circle(t, x0, y0, r): return((x0 + r*math.cos(t), y0 + r*math.sin(t)))

def rectangle(A, B, C, D):
    side = random.randint(0, 3)    
    if side == 0:  # Dolny bok
        x = random.uniform(A[0], B[0])
        y = A[1]
    elif side == 1:  # Górny bok
        x = random.uniform(A[0], B[0])
        y = C[1]
    elif side == 2:  # Lewy bok
        x = A[0]
        y = random.uniform(A[1], C[1])
    else:  # Prawy bok
        x = B[0]
        y = random.uniform(B[1], D[1])
    return (x, y)

def square(a, axis, diag):
    points = [(0, 0), (0, a), (a, a), (a, 0)]
    for _ in range(axis):
        x = random.uniform(0, a)
        points.append((x, 0.0))
        
    for _ in range(axis):
        y = random.uniform(0, a)
        points.append((0.0, y))
        
    for _ in range(diag):
        t = random.uniform(0, a)
        points.append((t, t))
        
    for _ in range(diag):
        t = random.uniform(0, a)
        points.append((t, a - t))
        
    return points

def draw(Ax, Ay, Bx, By, Cx, Cy, Dx, Dy):
    import matplotlib.pyplot as plt

    output_dir = PROJECT_ROOT / "output/images"
    output_dir.mkdir(parents=True, exist_ok=True)
    plt.scatter(Ax, Ay, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig(output_dir / "A.png", dpi=300, bbox_inches='tight')
    plt.clf()
    plt.scatter(Bx, By, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig(output_dir / "B.png", dpi=300, bbox_inches='tight')
    plt.clf()
    plt.scatter(Cx, Cy, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig(output_dir / "C.png", dpi=300, bbox_inches='tight')
    plt.clf()
    plt.scatter(Dx, Dy, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig(output_dir / "D.png", dpi=300, bbox_inches='tight')
    plt.clf()

def write(Ax, Ay, Bx, By, Cx, Cy, Dx, Dy):
    data_dir = PROJECT_ROOT / "data"
    data_dir.mkdir(parents=True, exist_ok=True)
    datasets = {
        "a.in": (Ax, Ay),
        "b.in": (Bx, By),
        "c.in": (Cx, Cy),
        "d.in": (Dx, Dy),
    }
    for filename, (xs, ys) in datasets.items():
        with (data_dir / filename).open("w", encoding="utf-8") as f:
            print(len(xs), file=f)
            for x, y in zip(xs, ys):
                print(x, file=f)
                print(y, file=f)

def a(n, xmin, xmax, ymin, ymax, Ax, Ay):
    for i in range(n):
        Ax.append(random.uniform(xmin, xmax))
        Ay.append(random.uniform(ymin, ymax))

def b(n, x0, y0, r, Bx, By):
    for i in range(n):
        p = circle(random.uniform(0, 2*math.pi), x0, y0, r)
        Bx.append(p[0])
        By.append(p[1])
        
def generate_random_points(count=100, seed=None, draw_images=True):
    if seed is not None:
        random.seed(seed)

    Ax, Ay, Bx, By, Cx, Cy, Dx, Dy = [], [], [], [], [], [], [], []
    a(count, -100, 100, -100, 100, Ax, Ay)
    b(count, 0, 0, 10, Bx, By)
    for _ in range(count):
        p = rectangle((-10, -10), (10, -10), (10, 10), (-10, 10))
        Cx.append(p[0])
        Cy.append(p[1])

    D = square(10, 25, 20)
    for d in D:
        Dx.append(d[0])
        Dy.append(d[1])

    if draw_images:
        draw(Ax, Ay, Bx, By, Cx, Cy, Dx, Dy)
    write(Ax, Ay, Bx, By, Cx, Cy, Dx, Dy)


def main():
    parser = argparse.ArgumentParser(description="Generate convex hull test points.")
    parser.add_argument("-n", "--count", type=int, default=100)
    parser.add_argument("-s", "--seed", type=int)
    parser.add_argument("--no-draw", action="store_true")
    args = parser.parse_args()
    generate_random_points(args.count, args.seed, not args.no_draw)


if __name__ == "__main__":
    main()
