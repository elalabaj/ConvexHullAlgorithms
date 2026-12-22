import random
import math
import matplotlib.pyplot as plt
import random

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
    plt.scatter(Ax, Ay, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig("A.png", dpi=300, bbox_inches='tight')
    plt.clf()
    plt.scatter(Bx, By, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig("B.png", dpi=300, bbox_inches='tight')
    plt.clf()
    plt.scatter(Cx, Cy, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig("C.png", dpi=300, bbox_inches='tight')
    plt.clf()
    plt.scatter(Dx, Dy, color='blue', marker='.', s=5, alpha=0.8)
    plt.savefig("D.png", dpi=300, bbox_inches='tight')
    plt.clf()

def write(Ax, Ay, Bx, By, Cx, Cy, Dx, Dy):
    with open("data/a.in", "w", encoding="utf-8") as f: 
        print(len(Ax), file=f)
        for i in range(len(Ax)):
            print(Ax[i], file=f)
            print(Ay[i], file=f)

    with open("data/b.in", "w", encoding="utf-8") as f: 
        print(len(Bx), file=f)
        for i in range(len(Bx)):
            print(Bx[i], file=f)
            print(By[i], file=f)

    with open("data/c.in", "w", encoding="utf-8") as f: 
        print(len(Cx), file=f)
        for i in range(len(Cx)):
            print(Cx[i], file=f)
            print(Cy[i], file=f)

    with open("data/d.in", "w", encoding="utf-8") as f: 
        print(len(Dx), file=f)
        for i in range(len(D)):
            print(Dx[i], file=f)
            print(Dy[i], file=f)

def a(n, xmin, xmax, ymin, ymax, Ax, Ay):
    for i in range(n):
        Ax.append(random.uniform(xmin, xmax))
        Ay.append(random.uniform(ymin, ymax))

def b(n, x0, y0, r, Bx, By):
    for i in range(n):
        p = circle(random.uniform(0, 2*math.pi), x0, y0, r)
        Bx.append(p[0])
        By.append(p[1])
        
Ax, Ay, Bx, By, Cx, Cy, Dx, Dy = [], [], [], [], [], [], [], []
a(100, -100, 100, -100, 100, Ax, Ay)
b(100, 0, 0, 10, Bx, By)
nc = 100
for i in range(nc): 
    p = rectangle((-10, -10), (10, -10), (10, 10), (-10, 10))
    Cx.append(p[0])
    Cy.append(p[1])

D = square(10, 25, 20)
for d in D:
    Dx.append(d[0])
    Dy.append(d[1])
draw(Ax, Ay, Bx, By, Cx, Cy, Dx, Dy)
write(Ax, Ay, Bx, By, Cx, Cy, Dx, Dy)
