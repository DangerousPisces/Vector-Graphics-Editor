#include "line.hpp"
#include <string>
#include <cmath> 
#include <algorithm>

Line::Line(double x1, double y1, double x2, double y2, int sw, const std::string& s, const std::string& f) 
    : GraphicsObject(std::min(x1, x2), std::min(y1, y2), std::abs(x2 - x1), std::abs(y2 - y1), sw, s, f), 
      x1_(x1), y1_(y1), x2_(x2), y2_(y2) {} // Maps start/end points to an Axis-Aligned Bounding Box (AABB)

double Line::getX1() const { return x1_; }
double Line::getY1() const { return y1_; }
double Line::getX2() const { return x2_; }
double Line::getY2() const { return y2_; } 

void Line::setCoordsL(double x1, double y1) { 
    x1_ = x1;  
    y1_ = y1; 
    
    setWidth(std::abs(x2_ - x1_)); 
    setHeight(std::abs(y2_ - y1_));
    setCoords(std::min(x1_, x2_), std::min(y1_, y2_)); // Recalculates anchor point based on new start point
}

void Line::setCoordsR(double x2, double y2) { 
    x2_ = x2; 
    y2_ = y2; 
    
    setWidth(std::abs(x2_ - x1_)); 
    setHeight(std::abs(y2_ - y1_));
    setCoords(std::min(x1_, x2_), std::min(y1_, y2_));
}

void Line::move(double dx, double dy) {
    x1_ += dx; x2_ += dx; // Updates start/end coordinates for correct rendering
    y1_ += dy; y2_ += dy;
    
    GraphicsObject::move(dx, dy); 
}

void Line::resize(double dw, double dh) {
    double new_w = std::max(width_ + dw, 5.0);
    double new_h = std::max(height_ + dh, 5.0);

    // Determines directionality to preserve line orientation during resize
    if (x1_ <= x2_) {
        x1_ = x_;
        x2_ = x_ + new_w;
    } else {
        x1_ = x_ + new_w;
        x2_ = x_;
    }

    if (y1_ <= y2_) {
        y1_ = y_;
        y2_ = y_ + new_h;
    } else {
        y1_ = y_ + new_h;
        y2_ = y_;
    }

    setWidth(new_w);
    setHeight(new_h);
}

std::string Line::getType() const {
    return "line";
}

bool Line::contains(double x, double y) const {
    double t = 5.0 + stroke_width_ / 2.0; // Threshold
    
    // Bounding Box Check 
    if (x < std::min(x1_, x2_) - t || x > std::max(x1_, x2_) + t ||
        y < std::min(y1_, y2_) - t || y > std::max(y1_, y2_) + t) {
        return false;
    }
    // Distance Check 
    double dx = x2_ - x1_;
    double dy = y2_ - y1_;
    double cross_product = dx * (y - y1_) - dy * (x - x1_);
    double length_sq = dx * dx + dy * dy;

    return (cross_product * cross_product) <= (t * t * length_sq);
}