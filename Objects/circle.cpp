#include "circle.hpp"
#include <cmath>
#include <algorithm>

Circle::Circle(double cx, double cy, double r, int sw, const std::string& s, const std::string& f) 
    : GraphicsObject(cx - r, cy - r, 2 * r, 2 * r, sw, s, f), 
    center_x_(cx), center_y_(cy), radius_(r) {}

double Circle::getCenterX() const {
    return center_x_; 
}

double Circle::getCenterY() const {
    return center_y_; 
}    

double Circle::getRadius() const {
    return radius_; 
}

void Circle::setCenter(double cx, double cy) { 
    center_x_ = cx; 
    center_y_ = cy; 
    setCoords(cx - radius_, cy - radius_);
}

void Circle::setRadius(double r) { 
    radius_ = r; 
    setWidth(2 * r); 
    setHeight(2 * r); 
    setCoords(center_x_ - r, center_y_ - r);
}

void Circle::move(double dx, double dy) {
    center_x_ += dx;
    center_y_ += dy;
    GraphicsObject::move(dx, dy);
}

void Circle::resize(double dw, double dh) {
    
    double delta = (std::abs(dw) > std::abs(dh)) ? dw : dh;
    double nr = std::max(radius_ + (delta/2.0), 5.0);
    setRadius(nr);

}

std::string Circle::getType() const {
    return "circle";
}