#include "../../include/convex_hull.hpp"
#include <algorithm>
#include <cmath>

using convex_hull::Point;
using convex_hull::point;
using convex_hull::cross;
using convex_hull::EPSILON;
using convex_hull::Step;

std::vector<point> ordered_visible_hull(std::vector<point> discovered) {
    if (discovered.empty()) return discovered;

    if (discovered.size() > 1) {
        double cx = 0.0;
        double cy = 0.0;
        for (const point& p : discovered) {
            cx += p.x;
            cy += p.y;
        }
        cx /= discovered.size();
        cy /= discovered.size();

        std::sort(discovered.begin(), discovered.end(), [cx, cy](const point& a, const point& b) {
            double angle_a = std::atan2(a.y - cy, a.x - cx);
            double angle_b = std::atan2(b.y - cy, b.x - cx);
            if (std::abs(angle_a - angle_b) > EPSILON) return angle_a < angle_b;
            return convex_hull::distance({cx, cy}, a) < convex_hull::distance({cx, cy}, b);
        });
    }

    return convex_hull::closed_hull(discovered);
}

void find_hull(
    std::vector<point>& points,
    point a,
    point b,
    std::vector<point>& hull,
    std::vector<point>& discovered,
    std::vector<Step>& steps
) {
    if (points.empty()) return;

    point farthest = points[0]; 
    double max_distance = cross(a, b, farthest);
    for (const auto& p : points) {
        double distance = cross(a, b, p);
        if (distance > max_distance + EPSILON) {
            max_distance = distance;
            farthest = p;
        }
    }
    TRACE_PUSH(steps, convex_hull::make_step({a, b}, ordered_visible_hull(discovered)));
    TRACE_PUSH(steps, convex_hull::make_step({a, farthest, b}, ordered_visible_hull(discovered)));

    std::vector<point> left, right;
    for (const auto& p : points) {
        if (p == farthest || p == a || p == b) continue;
        if (cross(a, farthest, p) > EPSILON) left.push_back(p);
        else if (cross(farthest, b, p) > EPSILON) right.push_back(p);
    }
    bool already_discovered = false;
    for (const point& p : discovered) {
        if (p == farthest) {
            already_discovered = true;
            break;
        }
    }
    if (!already_discovered) discovered.push_back(farthest);
    TRACE_PUSH(steps, convex_hull::make_step({a, farthest, b}, ordered_visible_hull(discovered)));

    find_hull(left, a, farthest, hull, discovered, steps);
    hull.push_back(farthest);
    find_hull(right, farthest, b, hull, discovered, steps);
}

std::vector<point> hull(const std::vector<point>& points) {
    std::vector<Step> steps;
    int n = points.size();
    if (n < 3) {
        TRACE_PUSH(steps, convex_hull::make_step({}, convex_hull::closed_hull(points)));
        if (!convex_hull::write_trace("quick-hull", steps)) {
            std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
        }
        return points;
    }

    std::vector<point> hull;
    point leftmost = points[0];
    point rightmost = points[0];
    for (const auto& p : points) {
        if (p.x < leftmost.x || (abs(p.x - leftmost.x) <= EPSILON && p.y < leftmost.y)) {
            leftmost = p;
        }
        if (p.x > rightmost.x || (abs(p.x - rightmost.x) <= EPSILON && p.y > rightmost.y)) {
            rightmost = p;
        }
    }
    std::vector<point> discovered = {leftmost, rightmost};
    TRACE_PUSH(steps, convex_hull::make_step({leftmost, rightmost}, ordered_visible_hull(discovered)));

    std::vector<point> above, below;
    for (const auto& p : points) {
        if (p == leftmost || p == rightmost) continue;
        double side = cross(leftmost, rightmost, p);
        if (side > EPSILON) above.push_back(p);
        else if (side < -EPSILON) below.push_back(p);
    }

    std::vector<point> upper;
    upper.push_back(leftmost);
    std::vector<point> upper_rest;
    find_hull(above, leftmost, rightmost, upper_rest, discovered, steps);
    upper.insert(upper.end(), upper_rest.begin(), upper_rest.end());
    upper.push_back(rightmost);

    std::vector<point> lower;
    find_hull(below, rightmost, leftmost, lower, discovered, steps);

    hull.clear();
    hull.insert(hull.end(), upper.begin(), upper.end());
    hull.insert(hull.end(), lower.begin(), lower.end());

    TRACE_PUSH(steps, convex_hull::make_step({}, convex_hull::closed_hull(hull)));
    if (!convex_hull::write_trace("quick-hull", steps)) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }

    return hull;
}

int main() {
    std::vector<point> points = convex_hull::read_points(std::cin);
    std::vector<point> hull_points = hull(points);
    std::cout << hull_points.size() << std::endl;
#ifdef BENCHMARK
    for (const point& p : hull_points) {
        std::cout << p.x << " " << p.y << std::endl;
    }
#endif

    return 0;
}
