#include "freehand_sketch.hpp"
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

FreeHand::FreeHand(double x, double y, int sw, const std::string& s, const std::string& f) 
    : GraphicsObject(x, y, 1.0, 1.0, sw, s, f) { 
    points_.push_back({x, y});
}

void FreeHand::addPoint(double x, double y) {
    points_.push_back({x, y});

    // Re-calculates the bounding box to encapsulate all recorded points
    auto [min_x_it, max_x_it] = std::minmax_element(points_.begin(), points_.end(),
        [](const auto& a, const auto& b) { return a.first < b.first; });

    auto [min_y_it, max_y_it] = std::minmax_element(points_.begin(), points_.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });

    setWidth(max_x_it->first - min_x_it->first);
    setHeight(max_y_it->second - min_y_it->second);
    setCoords(min_x_it->first, min_y_it->second); // Updates anchor to top-left of the path
}

const std::vector<std::pair<double, double>>& FreeHand::getPoints() const { return points_; }

void FreeHand::move(double dx, double dy) {
    for (auto& point : points_) {
        point.first += dx;
        point.second += dy;
    }
    GraphicsObject::move(dx, dy);
}

void FreeHand::resize(double dw, double dh) {
    double new_w = std::max(width_ + dw, 5.0);
    double new_h = std::max(height_ + dh, 5.0);

    // Calculates scaling factors for X and Y axes
    double sx = (width_ > 0) ? new_w / width_ : 1.0;
    double sy = (height_ > 0) ? new_h / height_ : 1.0;

    for (auto& point : points_) {
        double rel_x = point.first - x_; // Gets point position relative to top-left anchor
        double rel_y = point.second - y_;

        point.first = x_ + (rel_x * sx); // Scales relative horizontal distance
        point.second = y_ + (rel_y * sy);
    }

    setWidth(new_w);
    setHeight(new_h);
}

std::string FreeHand::getType() const {
    return "sketch";
}

bool FreeHand::contains(double x, double y) const {
    if (points_.size() < 2) return false;

    double t = 5.0 + stroke_width_ / 2.0;

    // Checks if the click is outside the entire object's area immediately
    if (x < x_ - t || x > x_ + width_ + t || 
        y < y_ - t || y > y_ + height_ + t) {
        return false;
    }

    for (size_t i = 0; i < points_.size() - 1; ++i) {
        double x1 = points_[i].first;
        double y1 = points_[i].second;
        double x2 = points_[i + 1].first;
        double y2 = points_[i + 1].second;
        
        if (x < std::min(x1, x2) - t || x > std::max(x1, x2) + t ||
            y < std::min(y1, y2) - t || y > std::max(y1, y2) + t) {
            continue; 
        }

        double dx = x2 - x1;
        double dy = y2 - y1;
        double cross_product = dx * (y - y1) - dy * (x - x1);
        double length_sq = dx * dx + dy * dy;

        if ((cross_product * cross_product) <= (t * t * length_sq)) {
            return true; 
        }
    }

    return false;
}