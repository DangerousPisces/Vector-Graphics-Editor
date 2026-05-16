#include "graphics_object.hpp"

GraphicsObject::GraphicsObject(double x, double y, double w, double h, int sw, const std::string& s, const std::string& f) 
    : x_(x), y_(y), width_(w), height_(h), stroke_width_(sw), stroke_(s), fill_(f) {}

GraphicsObject::~GraphicsObject() = default;

double GraphicsObject::getX() const { return x_; }
double GraphicsObject::getY() const { return y_; }
double GraphicsObject::getHeight() const { return height_; }
double GraphicsObject::getWidth() const { return width_; }
int GraphicsObject::getStrokeWidth() const { return stroke_width_; }
const std::string& GraphicsObject::getStroke() const { return stroke_; }
const std::string& GraphicsObject::getFill() const { return fill_; }

void GraphicsObject::setCoords(double x, double y) { x_ = x; y_ = y; }
void GraphicsObject::setHeight(double h) { height_ = h; }
void GraphicsObject::setWidth(double w) { width_ = w; }
void GraphicsObject::setStrokeWidth(int sw) { stroke_width_ = sw; }
void GraphicsObject::setStroke(const std::string& s) { stroke_ = s; }
void GraphicsObject::setFill(const std::string& f) { fill_ = f; }

void GraphicsObject::move(double dx, double dy) {
    x_ += dx;
    y_ += dy;
}
bool GraphicsObject::contains(double x, double y) const {
    if (x >= x_ && x <= x_ + width_ && y >= y_ && y <= y_ + height_) return true;
    
    return false;
}