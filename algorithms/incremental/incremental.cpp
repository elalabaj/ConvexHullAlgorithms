#include<bits/stdc++.h>
#include "../../include/convex_hull.hpp"

using namespace std;

using convex_hull::EPSILON; using convex_hull::Point; using convex_hull::Step; using convex_hull::cross; using convex_hull::point;

const double epislon = EPSILON;

namespace convex_hull {
    bool operator<(const Point &a, const Point &b){ if(a.x != b.x) return a.x < b.x; return a.y < b.y; }
}

using Log = function<void(vector<point>)>;

void add(set<point> &S, point p, const Log &log){
    if(S.find(p) != S.end()) return;
    auto r = S.lower_bound(p);
    
    if(r != S.begin() && r != S.end()){
        log({*prev(r), p, *r});
        if(cross(*prev(r), *r, p) <= epislon) return;
    }
    
    auto it = S.insert(r, p);
    while(it != S.begin() && prev(it) != S.begin()){
        auto b = prev(it), a = prev(b);
        log({*a, *b, p});
        if(cross(*a, *b, p) < -epislon) break;
        S.erase(b);
    }
    while(next(it) != S.end() && next(it, 2) != S.end()){
        auto b = next(it), c = next(b);
        log({p, *b, *c});
        if(cross(p, *b, *c) < -epislon) break;
        S.erase(b);
    }

    vector<point> edges;
    if(it != S.begin()) edges.push_back(*prev(it));
    edges.push_back(p);
    if(next(it) != S.end()) edges.push_back(*next(it));
    log(edges);
}

vector<point> negated(vector<point> V){
    for(point &p : V) p = {-p.x, -p.y};
    return V;
}

vector<point> current_hull(const set<point> &upper, const set<point> &lower){
    vector<point> H = negated(vector<point>(lower.rbegin(), lower.rend()));
    H.insert(H.end(), upper.rbegin(), upper.rend());
    return convex_hull::closed_hull(H);
}

vector<point> hull(vector<point> &P){
    set<point> upper, lower;
    vector<Step> steps;

    Log log_upper = [&](vector<point> edges){
        steps.push_back({edges, current_hull(upper, lower)});
    };
    Log log_lower = [&](vector<point> edges){
        steps.push_back({negated(edges), current_hull(upper, lower)});
    };

    for (point p : P) {
       add(upper, p, log_upper);
       point r = {-p.x, -p.y};
       add(lower, r, log_lower);
    }

    vector<point> H;
    if(upper.size() <= 1) H.assign(upper.begin(), upper.end());
    else{
        for(auto it = lower.rbegin(); it != lower.rend(); it++) H.push_back({-(*it).x, -(*it).y});
        H.pop_back();
        for(auto it = upper.rbegin(); it != upper.rend(); ++it) H.push_back(*it);
        H.pop_back();
    }

    steps.push_back({{}, convex_hull::closed_hull(H)});
    if (!convex_hull::write_trace("incremental", steps)) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }
    return H;
}

int main(){
    vector<point> P = convex_hull::read_points(cin);
    vector<point> H = hull(P);
    cout << H.size() << "\n";
    for(auto p : H) cout << p.x << " " << p.y << "\n";
}