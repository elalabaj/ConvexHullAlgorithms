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
typedef long long ll;
point p0;

point bottom(point a, point b){
    if(a.y < b.y) return a;
    if(a.y > b.y) return b;
    if(a.x < b.x) return a;
    return b;
}

vector<point> conv(vector<point> &A, vector<Step> &steps){
    int n = A.size();
    point p = {INF, INF};
    for(auto it:A) p = bottom(p, it);
    p0 = p;
    sort(A.begin(), A.end(), [](const point &a, const point &b){
        double res = cross(p0, a, b);
        if(abs(res) > epislon) return res > 0;
        return distance(a, p0) < distance(b, p0);
    });

    vector<point> P;
    for(int i=0; i<n; i++){
        if(P.size()>1) TRACE_PUSH(steps, {{P[P.size()-1], A[i]}, P});
        while(P.size()>1 && cross(P[P.size()-2], P[P.size()-1], A[i]) <= epislon) {
            P.pop_back();
            if(P.size()>0) TRACE_PUSH(steps, {{P[P.size()-1], A[i]}, P});
        }
        P.push_back(A[i]);
        if(P.size()>1) TRACE_PUSH(steps, {{P[P.size()-2], P[P.size()-1]}, P});
    }

    TRACE_PUSH(steps, {{}, convex_hull::closed_hull(P)});

    return P;
}


bool better(point p, point q, point t){
    double c = cross(p, t, q);
    if(abs(c) > epislon) return c < 0;
    return distance(p, q) > distance(p, t);
}

point tangent(const vector<point> &V, point p){
    int n = V.size();
    auto beats = [&](int i, int j){ return better(p, V[i % n], V[j % n]); };
    auto isBest = [&](int i){ return !beats(i+1, i) && !beats(i+n-1, i); };

    if(isBest(0)) return V[0];
    int a = 0, b = n;
    while(b - a > 1){
        int c = (a+b)/2;
        if(isBest(c)) return V[c];
        bool upA = beats(a+1, a), upC = beats(c+1, c);
        bool left;
        if(upA) left = !upC || beats(a, c);
        else    left = !upC && beats(c, a);
        if(left) b = c;
        else a = c;
    }
    point best = V[a % n];
    for(int i=a+n-2; i<=a+n+3; i++)
        if(better(p, V[i % n], best)) best = V[i % n];
    return best;
}

pair<bool, vector<point>> ConditionalHull(const vector<point> &P, int h, vector<Step> &steps){
    int n = P.size();
    int k = ceil((double)n/h);

    vector<vector<point>> G(k);
    for(int i=0; i<k; i++)
        for(int j=i*h; j<min(n, (i+1)*h); j++) G[i].push_back(P[j]);

    vector<vector<point>> H(k);
    vector<vector<point>> mini;
    for(int i=0; i<k; i++){
        size_t first = steps.size();
        H[i] = conv(G[i], steps);
        for(size_t s=first; s<steps.size(); s++) steps[s].mini_hulls = mini;
        mini.push_back(convex_hull::closed_hull(H[i]));
    }

    vector<point> V;
    V.push_back({-INF, 0});
    point p = P[0];
    for(auto it : P) p = bottom(it, p);
    V.push_back(p);

    for(int i=0; i<h; i++){
        point p = V[i+1];
        point best;
        bool found = false;
        for(int j=0; j<k; j++){
            point t = tangent(H[j], p);
            if(t == p) continue;

            TRACE_PUSH(steps, {{p, t}, vector<point>(V.begin()+1, V.end()), mini});
            if(!found || better(p, t, best)){
                best = t;
                found = true;
            }
        }
        if(!found) return {true, {p}};

        TRACE_PUSH(steps, {{p, best}, vector<point>(V.begin()+1, V.end()), mini});
        if(best == V[1]){
            vector<point> W;
            for(int i=1; i<V.size(); i++) W.push_back(V[i]);
            return {true, W};
        }
        V.push_back(best);
    }

    return {false, {}};
}

vector<point> hull(const vector<point> &P){
    if(P.empty()) return {};
    int h = 2, n = P.size();
    bool succes = false;
    vector<point> V;
    vector<Step> steps;

    while(!succes){
        h = min((ll)h*h, (ll)n);
        pair<bool, vector<point>> ch = ConditionalHull(P, h, steps);
        succes = ch.first;
        V = ch.second;
    }

#ifndef BENCHMARK
    steps.push_back({{}, convex_hull::closed_hull(V), steps.back().mini_hulls});
#endif
    if (!convex_hull::write_trace("chan", steps)) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }
    return V;
}

int main(){
    vector<point> P = convex_hull::read_points(cin);
    vector<point> H = hull(P);

    cout << H.size() << "\n";
    for(auto p : H) cout << p.x << " " << p.y << "\n";
}