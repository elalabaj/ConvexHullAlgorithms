#include<bits/stdc++.h>
#include "json.hpp"

using namespace std;

const double INF = 2137213769;
const double epislon = 0.000000000000001;

struct point{double x, y;};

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

point p0;

double cross(const point &a, const point &b, const point &c){
    return (b.x - a.x)*(c.y - a.y) - (b.y - a.y)*(c.x - a.x);
}

double d(const point &a, const point &b){
    return (a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y);
}

bool operator<(const point &a, const point &b){
    double res = cross(p0, a, b);
    if(abs(res) > epislon) return res < 0;
    return d(a, p0) < d(b, p0);
}

point bottom(point a, point b){
    if(a.y < b.y) return a;
    if(a.y > b.y) return b;
    if(a.x < b.x) return a;
    return b;
}

vector<point> hull(vector<point> &A){
    vector<Step> steps;
    int n = A.size();
    point p = {INF, INF};
    for(auto it:A) p = bottom(p, it);
    p0 = p;
    sort(A.begin(), A.end());

    vector<point> P;
    for(int i=0; i<n; i++){
        // if(P.size() > 1) steps.push_back({{P[P.size()-1], A[i]}, P});
        while(P.size() > 1 && cross(P[P.size()-2], P[P.size()-1], A[i]) >= -epislon) P.pop_back();
        P.push_back(A[i]);
    }

    // json j = steps;
    // std::ofstream file("aGrahamSteps.json");
    // if (file.is_open()) {
    //     file << j.dump(4); 
    //     file.close();
    //     // std::cout << "Zapisano kroki do steps.json!" << std::endl;
    // } else {
    //     // std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    // }

    return P;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<point> A(n);
    for(int i=0; i<n; i++) cin >> A[i].x >> A[i].y;

    vector<point> P = hull(A);
    cout << P.size() << "\n";
    // for(auto p:P) cout << p.x <<  "\n" << p.y << "\n"; 
}