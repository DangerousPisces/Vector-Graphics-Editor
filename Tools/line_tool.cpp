#include "line_tool.hpp"

LineTool::LineTool(Canvas* canvas, ObjectStack* stack) 
    : Tool(canvas, stack), line_(nullptr), x1_(0.0), y1_(0.0) {}

void LineTool::mousePress(double x, double y) {
    x1_ = x;
    y1_ = y;

    auto new_line = std::make_unique<Line>(x, y, x, y, stroke_width_, stroke_, fill_);

    line_ = new_line.get();

    canvas_->addObject(std::move(new_line));
}

void LineTool::mouseMove(double x, double y) {
    if (line_ == nullptr) {
        return;
    }

    line_->setCoordsR(x, y);
}

void LineTool::mouseRelease(double x, double y) {
    if (line_) {
        if ((line_->getX1() == line_->getX2()) && (line_->getY1() == line_->getY2())) {
            canvas_->deleteObject(line_);
            line_ = nullptr;
            return;
        }
        if (stack_) {
            stack_->push(Action(line_));
        }
        line_ = nullptr;
    }
}