#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

#include "json.hpp"

namespace convex_hull {

#ifdef BENCHMARK
#define TRACE_PUSH(container, ...) ((void)0)
#else
#define TRACE_PUSH(container, ...) (container).push_back(__VA_ARGS__)
#endif

inline constexpr double EPSILON = 0.000000000000001;

struct Point {
    double x;
    double y;
};

bool operator==(const Point& a, const Point& b) {
    return a.x == b.x && a.y == b.y;
}

bool operator!=(const Point& a, const Point& b) {
    return !(a == b);
}

bool operator<(const Point& a, const Point& b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}

bool operator>(const Point& a, const Point& b) {
    return a.x > b.x || (a.x == b.x && a.y > b.y);
}

bool operator<=(const Point& a, const Point& b) {
    return !(a > b);
}

bool operator>=(const Point& a, const Point& b) {
    return !(a < b);
}

struct Step {
    std::vector<Point> current_edges;
    std::vector<Point> hull_edges;
    std::vector<std::vector<Point>> mini_hulls{};
    std::vector<std::vector<Point>> hulls;
    std::vector<std::vector<Point>> highlighted_segments;
    std::vector<int> hull_depths;
    int recursion_depth = 0;
    bool keep_depth_hulls = false;
};

using point = Point;

inline double cross(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.y - a.y)
         - (b.y - a.y) * (c.x - a.x);
}

inline double distance(const Point& a, const Point& b) {
    return (a.x - b.x) * (a.x - b.x)
         + (a.y - b.y) * (a.y - b.y);
}

inline std::vector<Point> read_points(std::istream& input) {
    int n = 0;
    input >> n;

    std::vector<Point> points;
    points.reserve(n > 0 ? n : 0);
    for (int i = 0; i < n; ++i) {
        Point point;
        input >> point.x >> point.y;
        points.push_back(point);
    }
    return points;
}

inline std::vector<Point> closed_hull(const std::vector<Point>& hull) {
    std::vector<Point> result = hull;
    if (!result.empty()) result.push_back(result.front());
    return result;
}

inline Step make_step(
    const std::vector<Point>& current_edges,
    const std::vector<Point>& hull_edges
) {
    Step step;
    if (!hull_edges.empty()) {
        step.hulls.push_back(hull_edges);
        step.hull_depths.push_back(0);
    }
    for (std::size_t i = 1; i < current_edges.size(); ++i) {
        step.highlighted_segments.push_back({
            current_edges[i - 1],
            current_edges[i]
        });
    }
    return step;
}

inline Step make_depth_step(
    const std::vector<std::vector<Point>>& hulls,
    const std::vector<int>& hull_depths,
    const std::vector<std::vector<Point>>& highlighted_segments,
    int recursion_depth
) {
    Step step;
    step.hulls = hulls;
    step.hull_depths = hull_depths;
    step.highlighted_segments = highlighted_segments;
    step.recursion_depth = recursion_depth;
    step.keep_depth_hulls = true;
    return step;
}

inline bool write_trace(const std::string& algorithm, const std::vector<Step>& steps) {
#ifdef BENCHMARK
    (void)algorithm;
    (void)steps;
    return true;
#else
    std::filesystem::create_directories("output/traces");
    std::ofstream file("output/traces/" + algorithm + ".json");
    if (!file.is_open()) return false;

    nlohmann::json json = nlohmann::json::array();
    for (const Step& step : steps) {
        bool legacy_schema =
            !step.current_edges.empty() ||
            !step.hull_edges.empty() ||
            !step.mini_hulls.empty();
        nlohmann::json step_json = legacy_schema
            ? nlohmann::json{
                {"current_edges", nlohmann::json::array()},
                {"hull_edges", nlohmann::json::array()},
                {"mini_hulls", nlohmann::json::array()}
            }
            : nlohmann::json{
            {"hulls", nlohmann::json::array()},
            {"highlighted_segments", nlohmann::json::array()},
            {"hull_depths", nlohmann::json::array()},
            {"recursion_depth", step.recursion_depth},
            {"keep_depth_hulls", step.keep_depth_hulls}
        };
        if (legacy_schema) {
            for (const Point& point : step.current_edges) {
                step_json["current_edges"].push_back(
                    nlohmann::json{{"x", point.x}, {"y", point.y}}
                );
            }
            for (const Point& point : step.hull_edges) {
                step_json["hull_edges"].push_back(
                    nlohmann::json{{"x", point.x}, {"y", point.y}}
                );
            }
            for (const auto& mini : step.mini_hulls) {
                nlohmann::json mini_json = nlohmann::json::array();
                for (const Point& point : mini) {
                    mini_json.push_back(
                        nlohmann::json{{"x", point.x}, {"y", point.y}}
                    );
                }
                step_json["mini_hulls"].push_back(mini_json);
            }
            json.push_back(step_json);
            continue;
        }
        for (const std::vector<Point>& hull : step.hulls) {
            nlohmann::json hull_json = nlohmann::json::array();
            for (const Point& point : hull) {
                hull_json.push_back(nlohmann::json{{"x", point.x}, {"y", point.y}});
            }
            step_json["hulls"].push_back(hull_json);
        }
        for (const std::vector<Point>& segment : step.highlighted_segments) {
            nlohmann::json segment_json = nlohmann::json::array();
            for (const Point& point : segment) {
                segment_json.push_back(nlohmann::json{{"x", point.x}, {"y", point.y}});
            }
            step_json["highlighted_segments"].push_back(segment_json);
        }
        for (int depth : step.hull_depths) {
            step_json["hull_depths"].push_back(depth);
        }
        json.push_back(step_json);
    }
    file << json.dump(4);
    return true;
#endif
}

} // namespace convex_hull