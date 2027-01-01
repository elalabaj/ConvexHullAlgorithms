import argparse
import json
import sys
import matplotlib.pyplot as plt
from pathlib import Path

def draw(A, P, mini_hulls=(), output_path=None):
    """
    Rysuje punkty z A oraz wielokąt z P, a następnie zapisuje wynik do pliku PNG.
    
    :param A: Lista par (x, y) reprezentujących punkty.
    :param P: Lista par (x, y) reprezentujących wierzchołki wielokąta.
    :param mini_hulls: Opcjonalna lista mini otoczek (list par (x, y)).
    :param output_path: Opcjonalna ścieżka pliku wynikowego.
    """
    plt.figure(figsize=(8, 8))
    
    # Rysowanie punktów ze zbioru A
    if A:
        x_A, y_A = zip(*A)
        plt.scatter(x_A, y_A, color='blue', label='Punkty A', zorder=3, s=50)
        
    # Rysowanie mini otoczek
    for i, polygon in enumerate(mini_hulls):
        x_M, y_M = zip(*polygon)
        plt.plot(x_M, y_M, color='gray', linewidth=1, alpha=0.7,
                 label='Mini otoczki' if i == 0 else None, zorder=1)

    # Rysowanie wielokąta z P
    if P:
        # Kopiujemy listę i upewniamy się, że wielokąt jest zamknięty
        P_closed = list(P)
        if P_closed[0] != P_closed[-1]:
            P_closed.append(P_closed[0])
            
        x_P, y_P = zip(*P_closed)
        plt.plot(x_P, y_P, color='red', marker='o', linestyle='-', linewidth=2, label='Wielokąt P', zorder=2)

    # Dodanie elementów dekoracyjnych wykresu
    plt.axhline(0, color='grey', linewidth=0.8, linestyle='--')
    plt.axvline(0, color='grey', linewidth=0.8, linestyle='--')
    plt.legend(loc='best')
    plt.grid(True, linestyle=':', alpha=0.7)
    plt.xlabel('Oś X')
    plt.ylabel('Oś Y')
    
    # Zapisanie wykresu do pliku
    if output_path is None:
        output_path = Path(__file__).resolve().parents[2] / "output/images/jarvis.png"
    output_path = Path(output_path)
    output_path.parent.mkdir(parents=True, exist_ok=True)
    plt.savefig(output_path, dpi=300, bbox_inches='tight')
    plt.close()
    # print("Wykres został zapisany jako 'Agraham.png'")

def getPoints(tokens):
    n = int(next(tokens))
    return [(float(next(tokens)), float(next(tokens))) for _ in range(n)]

def readMiniHulls(path):
    """Zwraca mini otoczki z ostatniego kroku śladu (pustą listę, jeśli ich brak)."""
    with open(path, encoding="utf-8") as f:
        steps = json.load(f)
    if not steps:
        return []
    return [[(pt["x"], pt["y"]) for pt in polygon]
            for polygon in steps[-1].get("mini_hulls", [])]

def main():
    parser = argparse.ArgumentParser(description="Draw points and their convex hull.")
    parser.add_argument("--steps", type=Path, help="trace file with mini hulls")
    parser.add_argument("--output", type=Path, help="output PNG file")
    args = parser.parse_args()

    tokens = iter(sys.stdin.read().split())
    A = getPoints(tokens)
    P = getPoints(tokens)
    mini_hulls = readMiniHulls(args.steps) if args.steps else []
    draw(A, P, mini_hulls, args.output)

if __name__ == "__main__":
    main()
