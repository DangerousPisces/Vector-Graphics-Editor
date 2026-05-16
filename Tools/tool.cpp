#include "tool.hpp"

Tool::Tool(Canvas* canvas, ObjectStack* stack, int sw, const std::string& s, const std::string& f) 
    : canvas_(canvas), stack_(stack), stroke_width_(sw), stroke_(s), fill_(f) {}

void Tool::setStrokeWidth(int w) {
    stroke_width_ = w;
}

void Tool::setStroke(const std::string& s) {
    stroke_ = s;
}

void Tool::setFill(const std::string& f) {
    fill_ = f;
}