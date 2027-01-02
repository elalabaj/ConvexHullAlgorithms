#include "../../include/convex_hull.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

using convex_hull::EPSILON;
using convex_hull::Point;
using convex_hull::Step;
using convex_hull::cross;
using convex_hull::point;

struct DescendantHull {
    std::vector<point> hull;
    int depth;
};

bool point_less(const point& a, const point& b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}

std::vector<point> monotone_chain(std::vector<point> points) {
    std::sort(points.begin(), points.end(), point_less);
    points.erase(std::unique(points.begin(), points.end(), [](const point& a, const point& b) {
        return a == b;
    }), points.end());

    if (points.size() <= 2) return points;

    std::vector<point> lower;
    for (const point& p : points) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size() - 2], lower.back(), p) <= EPSILON) {
            lower.pop_back();
        }
        lower.push_back(p);
    }

    std::vector<point> upper;
    for (auto it = points.rbegin(); it != points.rend(); ++it) {
        while (upper.size() >= 2 &&
               cross(upper[upper.size() - 2], upper.back(), *it) <= EPSILON) {
            upper.pop_back();
        }
        upper.push_back(*it);
    }

    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

int rightmost_index(const std::vector<point>& hull, bool upper) {
    int result = 0;
    for (int i = 1; i < static_cast<int>(hull.size()); ++i) {
        bool better_x = hull[i].x > hull[result].x;
        bool better_y = upper
            ? hull[i].y > hull[result].y
            : hull[i].y < hull[result].y;
        if (better_x ||
            (hull[i].x == hull[result].x && better_y)) {
            result = i;
        }
    }
    return result;
}

int leftmost_index(const std::vector<point>& hull, bool upper) {
    int result = 0;
    for (int i = 1; i < static_cast<int>(hull.size()); ++i) {
        bool better_x = hull[i].x < hull[result].x;
        bool better_y = upper
            ? hull[i].y > hull[result].y
            : hull[i].y < hull[result].y;
        if (better_x ||
            (hull[i].x == hull[result].x && better_y)) {
            result = i;
        }
    }
    return result;
}

std::pair<int, int> tangent(
    const std::vector<point>& left,
    const std::vector<point>& right,
    bool upper
) {
    for (int i = 0; i < static_cast<int>(left.size()); ++i) {
        for (int j = 0; j < static_cast<int>(right.size()); ++j) {
            bool support = true;
            for (const point& p : left) {
                double turn = cross(left[i], right[j], p);
                if ((upper && turn > EPSILON) ||
                    (!upper && turn < -EPSILON)) {
                    support = false;
                    break;
                }
            }
            if (!support) continue;
            for (const point& p : right) {
                double turn = cross(left[i], right[j], p);
                if ((upper && turn > EPSILON) ||
                    (!upper && turn < -EPSILON)) {
                    support = false;
                    break;
                }
            }
            if (support) return {i, j};
        }
    }
    return {0, 0};
}

std::vector<point> merge_hulls(
    const std::vector<point>& left,
    const std::vector<point>& right,
    std::vector<Step>& steps,
    int recursion_depth,
    const std::vector<DescendantHull>& descendants
) {
#ifdef DEBUG_MERGE
    if (left.size() + right.size() >= 2) {
        std::cerr << "MERGE " << left.size() << " " << right.size() << "\n";
        for (const point& p : left) std::cerr << " L " << p.x << "," << p.y;
        for (const point& p : right) std::cerr << " R " << p.x << "," << p.y;
        std::cerr << "\n";
    }
#endif
    if (left.empty()) return right;
    if (right.empty()) return left;

    if (left.size() < 3 || right.size() < 3) {
        std::vector<point> all = left;
        all.insert(all.end(), right.begin(), right.end());
        std::vector<point> result = monotone_chain(all);
        std::vector<std::vector<point>> visible_hulls;
        std::vector<int> visible_depths;
        if (recursion_depth == 1) {
            for (const DescendantHull& descendant : descendants) {
                visible_hulls.push_back(convex_hull::closed_hull(descendant.hull));
                visible_depths.push_back(descendant.depth);
            }
        } else {
            visible_hulls.push_back(convex_hull::closed_hull(left));
            visible_hulls.push_back(convex_hull::closed_hull(right));
            visible_depths = {
                recursion_depth + 1,
                recursion_depth + 1
            };
        }
        steps.push_back(convex_hull::make_depth_step(
            visible_hulls,
            visible_depths,
            {},
            recursion_depth
        ));
        steps.push_back(convex_hull::make_depth_step(
            {convex_hull::closed_hull(result)},
            {recursion_depth},
            {},
            recursion_depth
        ));
        return result;
    }

    auto upper = tangent(left, right, true);
    auto lower = tangent(left, right, false);
    int upper_left = upper.first;
    int upper_right = upper.second;
    int lower_left = lower.first;
    int lower_right = lower.second;

    std::vector<std::vector<point>> visible_hulls;
    std::vector<int> visible_depths;
    if (recursion_depth == 1) {
        for (const DescendantHull& descendant : descendants) {
            visible_hulls.push_back(convex_hull::closed_hull(descendant.hull));
            visible_depths.push_back(descendant.depth);
        }
    } else {
        visible_hulls.push_back(convex_hull::closed_hull(left));
        visible_hulls.push_back(convex_hull::closed_hull(right));
        visible_depths = {
            recursion_depth + 1,
            recursion_depth + 1
        };
    }
    steps.push_back(convex_hull::make_depth_step(
        visible_hulls,
        visible_depths,
        {
            {left[upper_left], right[upper_right]},
            {left[lower_left], right[lower_right]}
        },
        recursion_depth
    ));

    std::vector<point> merged;
    merged.push_back(left[upper_left]);
    merged.push_back(right[upper_right]);

    auto right_chain = [&](int direction) {
        std::vector<point> chain;
        int right_index = upper_right;
        while (right_index != lower_right) {
            right_index = direction > 0
                ? (right_index + 1) % static_cast<int>(right.size())
                : (right_index - 1 + static_cast<int>(right.size()))
                    % static_cast<int>(right.size());
            chain.push_back(right[right_index]);
        }
        return chain;
    };
    std::vector<point> right_next = right_chain(1);
    std::vector<point> right_previous = right_chain(-1);
    auto sum_x = [](const std::vector<point>& chain) {
        double sum = 0.0;
        for (const point& p : chain) sum += p.x;
        return sum;
    };
    auto exterior = [&](const std::vector<point>& chain) {
        if (chain.size() <= 1) return false;
        double left_side = cross(
            right[upper_right],
            right[lower_right],
            left[upper_left]
        );
        for (std::size_t i = 0; i + 1 < chain.size(); ++i) {
            double chain_side = cross(
                right[upper_right],
                right[lower_right],
                chain[i]
            );
            if (left_side * chain_side >= -EPSILON) return false;
        }
        return true;
    };
    bool next_exterior = exterior(right_next);
    bool previous_exterior = exterior(right_previous);
    const std::vector<point>& right_chosen =
        next_exterior && !previous_exterior
            ? right_next
            : previous_exterior && !next_exterior
                ? right_previous
                : sum_x(right_next) > sum_x(right_previous)
                    ? right_next
                    : right_previous;
    for (const point& p : right_chosen) {
        merged.push_back(p);
    }

    if (lower_left != upper_left) {
        merged.push_back(left[lower_left]);
    }

    auto left_chain = [&](int direction) {
        std::vector<point> chain;
        int left_index = lower_left;
        while (left_index != upper_left) {
            left_index = direction > 0
                ? (left_index + 1) % static_cast<int>(left.size())
                : (left_index - 1 + static_cast<int>(left.size()))
                    % static_cast<int>(left.size());
            chain.push_back(left[left_index]);
        }
        return chain;
    };
    std::vector<point> left_next = left_chain(1);
    std::vector<point> left_previous = left_chain(-1);
    auto left_exterior = [&](const std::vector<point>& chain) {
        if (chain.size() <= 1) return false;
        double right_side = cross(
            left[lower_left],
            left[upper_left],
            right[upper_right]
        );
        for (std::size_t i = 0; i + 1 < chain.size(); ++i) {
            double chain_side = cross(
                left[lower_left],
                left[upper_left],
                chain[i]
            );
            if (right_side * chain_side >= -EPSILON) return false;
        }
        return true;
    };
    bool left_next_exterior = left_exterior(left_next);
    bool left_previous_exterior = left_exterior(left_previous);
    const std::vector<point>& left_chosen =
        left_next_exterior && !left_previous_exterior
            ? left_next
            : left_previous_exterior && !left_next_exterior
                ? left_previous
                : sum_x(left_next) < sum_x(left_previous)
                    ? left_next
                    : left_previous;
    for (const point& p : left_chosen) {
        merged.push_back(p);
    }

    std::vector<point> normalized = monotone_chain(merged);
#ifdef DEBUG_MERGE
    if (left.size() + right.size() >= 10) {
        std::cerr << "BEFORE";
        for (const point& p : merged) std::cerr << " " << p.x << "," << p.y;
        std::cerr << "\nAFTER";
        for (const point& p : normalized) std::cerr << " " << p.x << "," << p.y;
        std::cerr << "\n";
    }
#endif
    merged = normalized;
    steps.push_back(convex_hull::make_depth_step(
        {convex_hull::closed_hull(merged)},
        {recursion_depth},
        {},
        recursion_depth
    ));
#ifdef DEBUG_MERGE
    if (left.size() + right.size() >= 2) {
        std::cerr << "RESULT " << merged.size() << "\n";
    }
#endif
    return merged;
}

std::vector<point> find_hull(
    const std::vector<point>& points,
    int begin,
    int end,
    std::vector<Step>& steps,
    int recursion_depth,
    std::vector<DescendantHull>& descendants
) {
    int size = end - begin;
    if (size <= 3) {
        std::vector<point> base(points.begin() + begin, points.begin() + end);
        std::vector<point> result = monotone_chain(base);
        descendants.push_back({result, recursion_depth});
        steps.push_back(convex_hull::make_depth_step(
            {convex_hull::closed_hull(result)},
            {recursion_depth},
            {},
            recursion_depth
        ));
        return result;
    }

    if (points[begin].x == points[end - 1].x) {
        point minimum = points[begin];
        point maximum = points[begin];
        for (int i = begin + 1; i < end; ++i) {
            if (points[i].y < minimum.y) minimum = points[i];
            if (points[i].y > maximum.y) maximum = points[i];
        }
        std::vector<point> result = minimum == maximum
            ? std::vector<point>{minimum}
            : std::vector<point>{minimum, maximum};
        descendants.push_back({result, recursion_depth});
        steps.push_back(convex_hull::make_depth_step(
            {convex_hull::closed_hull(result)},
            {recursion_depth},
            {},
            recursion_depth
        ));
        return result;
    }

    int mid = begin + size / 2;
    std::vector<DescendantHull> left_descendants;
    std::vector<DescendantHull> right_descendants;
    std::vector<point> left = find_hull(
        points,
        begin,
        mid,
        steps,
        recursion_depth + 1,
        left_descendants
    );
    std::vector<point> right = find_hull(
        points,
        mid,
        end,
        steps,
        recursion_depth + 1,
        right_descendants
    );
    descendants = left_descendants;
    descendants.insert(
        descendants.end(),
        right_descendants.begin(),
        right_descendants.end()
    );
    return merge_hulls(
        left,
        right,
        steps,
        recursion_depth,
        descendants
    );
}

std::vector<point> hull(const std::vector<point>& input) {
    std::vector<point> points = input;
    std::sort(points.begin(), points.end(), point_less);
    points.erase(std::unique(points.begin(), points.end(), [](const point& a, const point& b) {
        return a == b;
    }), points.end());

    std::vector<Step> steps;
    if (points.empty()) {
        if (!convex_hull::write_trace("divide-and-conquer", steps)) {
            std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
        }
        return {};
    }

    std::vector<DescendantHull> descendants;
    std::vector<point> result = find_hull(
        points,
        0,
        static_cast<int>(points.size()),
        steps,
        0,
        descendants
    );
    steps.push_back(convex_hull::make_depth_step(
        {convex_hull::closed_hull(result)},
        {0},
        {},
        0
    ));
    if (!convex_hull::write_trace("divide-and-conquer", steps)) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu!" << std::endl;
    }
    return result;
}

int main() {
    const std::vector<point> points = convex_hull::read_points(std::cin);
    const std::vector<point> hull_points = hull(points);

    std::cout << hull_points.size() << std::endl;
    for (const Point& p : hull_points) {
        std::cout << p.x << " " << p.y << std::endl;
    }
    return 0;
}
