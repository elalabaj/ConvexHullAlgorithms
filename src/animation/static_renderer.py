import matplotlib.pyplot as plt
from pathlib import Path

def draw(A, P):
    """
    Rysuje punkty z A oraz wielokąt z P, a następnie zapisuje wynik do 'picture.png'.
    
    :param A: Lista par (x, y) reprezentujących punkty.
    :param P: Lista par (x, y) reprezentujących wierzchołki wielokąta.
    """
    plt.figure(figsize=(8, 8))
    
    # Rysowanie punktów ze zbioru A
    if A:
        x_A, y_A = zip(*A)
        plt.scatter(x_A, y_A, color='blue', label='Punkty A', zorder=3, s=50)
        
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
    output_path = Path(__file__).resolve().parents[2] / "output/images/jarvis.png"
    output_path.parent.mkdir(parents=True, exist_ok=True)
    plt.savefig(output_path, dpi=300, bbox_inches='tight')
    plt.close()
    # print("Wykres został zapisany jako 'Agraham.png'")

def getPoints():
    P = []
    n = int(input())
    for i in range(n):
        x = float(input())
        y = float(input())
        P.append((x, y))
    return P

A = getPoints()
P = getPoints()
# print(A)
# print(P)
draw(A, P)