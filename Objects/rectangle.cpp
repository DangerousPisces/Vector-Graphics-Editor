#include "rectangle.hpp"
#include <algorithm>

Rectangle::Rectangle(double x, double y, double w, double h, double rx, double ry, int sw, const std::string& s, const std::string& f) 
    : GraphicsObject(x, y, w, h, sw, s, f), 
      rx_(rx), ry_(ry) {}

double Rectangle::getRX() const { return rx_; }
double Rectangle::getRY() const { return ry_; }

void Rectangle::setRadius(double rx, double ry) { rx_ = rx; ry_ = ry; }

void Rectangle::resize(double dw, double dh) {
  double new_w = std::max(width_ + dw, 5.0);
  double new_h = std::max(height_ + dh, 5.0);

  setWidth(new_w); 
  setHeight(new_h);
}

std::string Rectangle::getType() const {
  return "rect";
}