#include "hexagon.hpp"
#include <string>
#include <cmath>
#include <algorithm>

Hexagon::Hexagon(double cx, double cy, double r, int sw, const std::string& s, const std::string& f) 
    : GraphicsObject(cx - r, cy - (1.732 * r / 2.0), 2.0 * r, 1.732 * r, sw, s, f), 
    center_x_(cx), center_y_(cy), radius_(r) {} // Maps radial geometry to rectangular bounding box

double Hexagon::getCenterX() const { return center_x_; }
double Hexagon::getCenterY() const { return center_y_; }
double Hexagon::getRadius() const { return radius_; }

void Hexagon::setCenter(double cx, double cy) { 
    center_x_ = cx; 
    center_y_ = cy; 
    
    double h = 1.732 * radius_;
    setCoords(cx - radius_, cy - h / 2.0); // Synchronizes GraphicsObject X/Y with center
}

void Hexagon::setRadius(double r) {  
    radius_ = r; 
    double w = 2.0 * r;
    double h = 1.732 * r;

    setWidth(w); 
    setHeight(h);
    setCoords(center_x_ - r, center_y_ - h / 2.0); // Recalculates top-left anchor point
}

void Hexagon::move(double dx, double dy) {
    center_x_ += dx; 
    center_y_ += dy;
    GraphicsObject::move(dx, dy); // Updates both radial center and AABB coordinates
}

void Hexagon::resize(double dw, double dh) {
    
    double delta = (std::abs(dw) > std::abs(dh)) ? dw : dh;
    double nr = std::max(radius_ + (delta / 2.0), 5.0); // Prevents radius from becoming too small
    setRadius(nr);
}

std::string Hexagon::getType() const {
    return "hex";
}