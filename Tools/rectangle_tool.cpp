#include "rectangle_tool.hpp"
#include <algorithm>
#include <cmath>

RectangleTool::RectangleTool(Canvas* canvas, ObjectStack* stack) 
    : Tool(canvas, stack), rect_(nullptr), start_x_(0.0), start_y_(0.0) {}

void RectangleTool::mousePress(double x, double y) {
    start_x_ = x; 
    start_y_ = y;

    auto new_rect = std::make_unique<Rectangle>(x, y, 0.0, 0.0, 0.0, 0.0, stroke_width_, stroke_, fill_);

    rect_ = new_rect.get();

    canvas_->addObject(std::move(new_rect));
}

void RectangleTool::mouseMove(double x, double y) {

    if (rect_ == nullptr) {
        return; 
    }

    double nx = std::min(start_x_, x); 
    double ny = std::min(start_y_, y);

    double nw = std::abs(x - start_x_);
    double nh = std::abs(y - start_y_);

    rect_->setCoords(nx, ny);
    rect_->setWidth(nw); 
    rect_->setHeight(nh);
}

void RectangleTool::mouseRelease(double x, double y) {
    if (rect_) {
        if (rect_->getWidth() == 0.0 && rect_->getHeight() == 0.0) {
           canvas_->deleteObject(rect_); 
           rect_ = nullptr; 
           return;
        }
        if (stack_) {
            stack_->push(Action(rect_));
        }
        rect_ = nullptr; 

    }
}