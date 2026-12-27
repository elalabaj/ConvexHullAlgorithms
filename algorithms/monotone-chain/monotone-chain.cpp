#include "../../include/convex_hull.hpp"
#include <vector>

using namespace std;
using convex_hull::EPSILON;
using convex_hull::Point;
using convex_hull::Step;
using convex_hull::cross;
using convex_hull::distance;
using convex_hull::point;

std::vector<point> hull(std::vector<point> &points) {
    std::vector<Step> steps;
    int n = points.size();
    if (n < 3) return points;

    std::sort(points.begin(), points.end(), [](const point &a, const point &b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });

    std::vector<point> upper, lower;
    for (const auto &p : points) {
        while (upper.size() >= 2) {
            steps.push_back({{upper[upper.size() - 2], upper.back(), p}, upper});
            if (cross(upper[upper.size() - 2], upper.back(), p) <= EPSILON) {
                upper.pop_back();
            } else {
                break;
            }
        }
        upper.push_back(p);
        steps.push_back({{upper[upper.size() - 2], upper.back()}, upper});
    }
    for (auto it = points.rbegin(); it != points.rend(); ++it) {
        const auto &p = *it;
        while (lower.size() >= 2) {
            steps.push_back({{lower[lower.size() - 2], lower.back(), p}, lower});
            if (cross(lower[lower.size() - 2], lower.back(), p) <= EPSILON) {
                lower.pop_back();
            } else {
                break;
            }
        }
        lower.push_back(p);
        steps.push_back({{lower[lower.size() - 2], lower.back()}, lower});
    }

    upper.pop_back();
    lower.pop_back();
    std::vector<point> hull;
    hull.insert(hull.end(), upper.begin(), upper.end());
    hull.insert(hull.end(), lower.begin(), lower.end());

    steps.push_back({{}, convex_hull::closed_hull(hull)});
    if (!convex_hull::write_trace("monotone-chain", steps)) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }

    return hull;
}

int main() {
    std::vector<point> points = convex_hull::read_points(std::cin);
    std::vector<point> hull_points = hull(points);
    std::cout << hull_points.size() << std::endl;
    for (const auto &p : hull_points) {
        std::cout << p.x << " " << p.y << std::endl;
    }
    return 0;
}