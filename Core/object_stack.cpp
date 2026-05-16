#include "object_stack.hpp"

ObjectStack::ObjectStack(Canvas* canvas) : canvas_(canvas) {}

void ObjectStack::push(Action action) {
    undo_stack_.push_back(std::move(action)); // Stores new action in history
    redo_stack_.clear(); // Invalidates redo history when a new action is performed
}

void ObjectStack::undo() {
    if (undo_stack_.empty()) return;

    Action action = std::move(undo_stack_.back()); // Extracts last action from history
    undo_stack_.pop_back();

    if (action.type == ActionType::MOVE) {
        action.shape->move(-action.dx, -action.dy);
    }

    else if (action.type == ActionType::DRAW) {
        action.removed_shape = canvas_->deleteObject(action.shape); // Removes newly drawn shape
    }

    else if (action.type == ActionType::DELETE) {
        action.shape = action.removed_shape.get(); // Restores pointer from stored ownership
        canvas_->addObject(std::move(action.removed_shape)); // Returns deleted object to canvas
    }

    else if (action.type == ActionType::RESIZE) {
        action.shape->resize(-action.dx, -action.dy); // Reverses dimension scaling
    }
    
    else if (action.type == ActionType::STYLE) {
        action.shape->setStroke(action.old_stroke);
        action.shape->setFill(action.old_fill);
        action.shape->setStrokeWidth(action.old_stroke_width);
    }


    redo_stack_.push_back(std::move(action));
}

void ObjectStack::redo() {
    if (redo_stack_.empty()) return;

    Action action = std::move(redo_stack_.back()); // Extracts last undone action
    redo_stack_.pop_back();

    if (action.type == ActionType::MOVE) {
        action.shape->move(action.dx, action.dy); // Re-applies coordinate displacement
    }

    else if (action.type == ActionType::DRAW) {
        action.shape = action.removed_shape.get();
        canvas_->addObject(std::move(action.removed_shape));
    }

    else if (action.type == ActionType::DELETE) {
        action.removed_shape = canvas_->deleteObject(action.shape);
    }

    else if (action.type == ActionType::RESIZE) {
        action.shape->resize(action.dx, action.dy);
    }

    else if (action.type == ActionType::STYLE) {
        action.shape->setStroke(action.new_stroke);
        action.shape->setFill(action.new_fill);
        action.shape->setStrokeWidth(action.new_stroke_width);
    }

    undo_stack_.push_back(std::move(action));
}

void ObjectStack::clear() {
    undo_stack_.clear(); // Wipes history (useful for New File or Clear Canvas)
    redo_stack_.clear();
}