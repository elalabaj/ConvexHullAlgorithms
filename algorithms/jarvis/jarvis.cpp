#include <bits/stdc++.h>
#include "../../include/json.hpp"

using namespace std;

const double epsilon = 0.000000000000001;

struct point { double x, y; };

struct Step {
    vector<point> current_edges;
    vector<point> hull_edges;  
};

using json = nlohmann::json;

void to_json(json& j, const point& p) {
    j = json{{"x", p.x}, {"y", p.y}};
}

void to_json(json& j, const Step& s) {
    j = json{
        {"current_edges", s.current_edges},
        {"hull_edges", s.hull_edges}
    };
}

double cross(const point &a, const point &b, const point &c){
    return (b.x - a.x)*(c.y - a.y) - (b.y - a.y)*(c.x - a.x);
}

double d(const point &a, const point &b){
    return (a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y);
}

vector<point> hull(const vector<point> &A){
    vector<Step> steps;
    int n = A.size();
    if (n < 3) return A;

    int start = 0;
    for(int i = 1; i < n; i++)
        if(A[i].x < A[start].x || (A[i].x == A[start].x && A[i].y < A[start].y)) 
            start = i;

    vector<point> P;
    int p = start;
    do {
        P.push_back(A[p]);
        int q = (p + 1) % n;
        for(int r = 0; r < n; r++){
            if(r == p) continue;
            steps.push_back({{A[p], A[q], A[r]}, P});
            double c = cross(A[p], A[q], A[r]);
            if(c < -epsilon) {
                q = r;
            } else if(abs(c) < epsilon && d(A[p], A[q]) < d(A[p], A[r])) {
                q = r;
            }
        }

        steps.push_back({
            {A[p], A[q]},
            P
        });
        p = q;
    } while(p != start);

    vector<point> closed_hull = P;
    if(!closed_hull.empty()) closed_hull.push_back(closed_hull.front());
    steps.push_back({{}, closed_hull});

    json j = steps;
    std::ofstream file("output/traces/jarvis.json");
    if (file.is_open()) {
        file << j.dump(4); 
        file.close();
        // std::cout << "Zapisano kroki do steps.json!" << std::endl;
    } else {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }

    return P;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;
    vector<point> A(n);
    for(int i = 0; i < n; i++) cin >> A[i].x >> A[i].y;

    vector<point> P = hull(A);
    cout << P.size() << "\n";
    // for(auto p : P) cout << p.x << "\n" << p.y << "\n";
}