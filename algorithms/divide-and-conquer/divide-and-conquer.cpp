#include "../../include/convex_hull.hpp"

#include <stdexcept>
#include <vector>

using convex_hull::Point;
using convex_hull::Step;
using convex_hull::point;
using convex_hull::cross;
using convex_hull::EPSILON;

std::vector<point> hull(const std::vector<point>& points) {
    return std::vector<point>();
}

int main() {
    const std::vector<point> points = convex_hull::read_points(std::cin);
    const std::vector<point> hull_points = hull(points);

    std::cout << hull_points.size() << std::endl;
    return 0;
}
