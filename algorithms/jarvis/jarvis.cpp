#include <bits/stdc++.h>
#include "../../include/convex_hull.hpp"

using namespace std;
using convex_hull::EPSILON;
using convex_hull::Point;
using convex_hull::Step;
using convex_hull::cross;
using convex_hull::distance;
using convex_hull::point;

const double epsilon = EPSILON;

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
            TRACE_PUSH(steps, convex_hull::make_step({A[p], A[q], A[r]}, P));
            double c = cross(A[p], A[q], A[r]);
            if(c < -epsilon) {
                q = r;
            } else if(abs(c) < epsilon && distance(A[p], A[q]) < distance(A[p], A[r])) {
                q = r;
            }
        }

        TRACE_PUSH(steps, convex_hull::make_step({A[p], A[q]}, P));
        p = q;
    } while(p != start);

    TRACE_PUSH(steps, convex_hull::make_step({}, convex_hull::closed_hull(P)));

    if (!convex_hull::write_trace("jarvis", steps)) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }

    return P;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<point> A = convex_hull::read_points(cin);
    if (A.empty() && cin.fail()) return 0;

    vector<point> P = hull(A);
    cout << P.size() << "\n";
#ifdef BENCHMARK
    for (const point& p : P) cout << p.x << " " << p.y << "\n";
#endif
    // for(auto p : P) cout << p.x << "\n" << p.y << "\n";
}