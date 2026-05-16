#include "hexagon_tool.hpp"
#include <cmath> 
#include <algorithm>

HexagonTool::HexagonTool(Canvas* canvas, ObjectStack* stack) 
    : Tool(canvas, stack), hex_(nullptr), center_x_(0.0), center_y_(0.0) {}

void HexagonTool::mousePress(double x, double y) {
    center_x_ = x; 
    center_y_ = y;

    auto new_hex = std::make_unique<Hexagon>(x, y, 0.0, stroke_width_, stroke_, fill_);

    hex_ = new_hex.get();

    canvas_->addObject(std::move(new_hex));
}

void HexagonTool::mouseMove(double x, double y) {

    if (hex_ == nullptr) {
        return; 
    }

    double dx = x - center_x_;
    double dy = y - center_y_;
    double radius = std::sqrt(dx * dx + dy * dy);

    hex_->setRadius(radius);
}

void HexagonTool::mouseRelease(double x, double y) {
    if (hex_) {
        if (hex_->getRadius() == 0.0) {
           canvas_->deleteObject(hex_); 
           hex_ = nullptr; 
           return;
        }

        if (stack_) {
            stack_->push(Action(hex_));
        }
        hex_ = nullptr; 
    }
}