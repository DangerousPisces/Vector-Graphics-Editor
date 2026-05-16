#include "freehand_tool.hpp"

FreeHandTool::FreeHandTool(Canvas* canvas, ObjectStack* stack) 
    : Tool(canvas, stack), free_hand_(nullptr) {}

void FreeHandTool::mousePress(double x, double y) {
    auto new_free_hand = std::make_unique<FreeHand>(x, y, stroke_width_, stroke_, fill_);

    free_hand_ = new_free_hand.get();

    canvas_->addObject(std::move(new_free_hand));
}

void FreeHandTool::mouseMove(double x, double y) {
    if (free_hand_ == nullptr) {
        return;
    }
    free_hand_->addPoint(x, y);
}

void FreeHandTool::mouseRelease(double x, double y) {
    if (free_hand_) {
        auto points = free_hand_->getPoints();
        if (points.size() < 2) {
            canvas_->deleteObject(free_hand_); 
            free_hand_ = nullptr;            
            return;
        }
        if (stack_) {
            stack_->push(Action(free_hand_)); // Commits the completed path to the undo stack
        }
        free_hand_ = nullptr;
    }
}