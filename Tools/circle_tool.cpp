#include "circle_tool.hpp"
#include <cmath> 
#include <algorithm>

CircleTool::CircleTool(Canvas* canvas, ObjectStack* stack) 
    : Tool(canvas, stack), circle_(nullptr), center_x_(0.0), center_y_(0.0) {}

void CircleTool::mousePress(double x, double y) {
    center_x_ = x; 
    center_y_ = y;

    // Creates a new circle with zero radius at the click location
    auto new_circle = std::make_unique<Circle>(x, y, 0.0, stroke_width_, stroke_, fill_);

    circle_ = new_circle.get();

    canvas_->addObject(std::move(new_circle)); // Transfers ownership to the Canvas
}

void CircleTool::mouseMove(double x, double y) {
    if (circle_ == nullptr) {
        return; 
    }

    double dx = x - center_x_;
    double dy = y - center_y_;
    double r = std::hypot(dx, dy); // Calculates Euclidean distance from center to mouse

    circle_->setRadius(r); // Dynamically updates radius to follow the cursor
}

void CircleTool::mouseRelease(double x, double y) {
    if (circle_) {
        if (circle_->getRadius() == 0.0) {
           canvas_->deleteObject(circle_); // Discards circle if the user didn't drag
           circle_ = nullptr; 
           return;
        }

        if (stack_) {
            stack_->push(Action(circle_));
        }
        circle_ = nullptr; // Resets tool state for the next interaction
    }
}