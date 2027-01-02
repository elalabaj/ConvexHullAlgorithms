#include<bits/stdc++.h>
#include "../../include/convex_hull.hpp"

using namespace std;
using convex_hull::EPSILON;
using convex_hull::Point;
using convex_hull::Step;
using convex_hull::cross;
using convex_hull::distance;
using convex_hull::point;

const double INF = 2137213769;
const double epislon = EPSILON;

point p0;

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
    sort(A.begin(), A.end(), [](const point &a, const point &b){
        double res = cross(p0, a, b);
        if(abs(res) > epislon) return res < 0;
        return distance(a, p0) < distance(b, p0);
    });

    vector<point> P;
    for(int i=0; i<n; i++){
        if(P.size()>1) TRACE_PUSH(steps, convex_hull::make_step({P[P.size()-1], A[i]}, P));
        while(P.size()>1 && cross(P[P.size()-2], P[P.size()-1], A[i]) >= -epislon) {
            P.pop_back();
            if(P.size()>0) TRACE_PUSH(steps, convex_hull::make_step({P[P.size()-1], A[i]}, P));
        }
        P.push_back(A[i]);
        if(P.size()>1) TRACE_PUSH(steps, convex_hull::make_step({P[P.size()-2], P[P.size()-1]}, P));
    }

    TRACE_PUSH(steps, convex_hull::make_step({}, convex_hull::closed_hull(P)));

    if (!convex_hull::write_trace("graham", steps)) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }

    return P;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<point> A = convex_hull::read_points(cin);

    vector<point> P = hull(A);
    cout << P.size() << "\n";
#ifdef BENCHMARK
    for (const point& p : P) cout << p.x << " " << p.y << "\n";
#endif
    // for(auto p:P) cout << p.x <<  "\n" << p.y << "\n";
}