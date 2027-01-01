#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

#include "json.hpp"

namespace convex_hull {

inline constexpr double EPSILON = 0.000000000000001;

struct Point {
    double x;
    double y;
};

bool operator==(const Point& a, const Point& b) {
    return a.x == b.x && a.y == b.y;
}

struct Step {
    std::vector<Point> current_edges;
    std::vector<Point> hull_edges;
    std::vector<std::vector<Point>> mini_hulls{};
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

inline bool write_trace(const std::string& algorithm, const std::vector<Step>& steps) {
    std::filesystem::create_directories("output/traces");
    std::ofstream file("output/traces/" + algorithm + ".json");
    if (!file.is_open()) return false;

    nlohmann::json json = nlohmann::json::array();
    for (const Step& step : steps) {
        nlohmann::json step_json{
            {"current_edges", nlohmann::json::array()},
            {"hull_edges", nlohmann::json::array()},
            {"mini_hulls", nlohmann::json::array()}
        };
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
    }
    file << json.dump(4);
    return true;
}

} // namespace convex_hull