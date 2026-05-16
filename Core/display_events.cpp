#include "Core/display.hpp"
#include <QMouseEvent>
#include <QKeyEvent>
#include <cmath>
#include "Tools/selection_tool.hpp"


void Display::mousePressEvent(QMouseEvent* event) {
    if (!current_tool_) return;
    setFocus(); current_tool_->mousePress(event->position().x(), event->position().y()); update(); // Redirects keyboard focus to the display on click
}

void Display::mouseMoveEvent(QMouseEvent* event) {
    if (!current_tool_) return;
    double x = event->position().x(), y = event->position().y();
    current_tool_->mouseMove(x, y); // Updates the cursor icon based on hover context (resize vs move)
    if (SelectionTool* selTool = dynamic_cast<SelectionTool*>(current_tool_)) {
        if (GraphicsObject* obj = selTool->getSelectedObject()) {
            double dist = std::hypot(x - (obj->getX() + obj->getWidth()), y - (obj->getY() + obj->getHeight()));
            if (dist < 10) setCursor(Qt::SizeFDiagCursor); // Diagonal Resize Cursor
            else if (obj->contains(x, y)) setCursor(Qt::SizeAllCursor); // Move Cursor
            else setCursor(Qt::ArrowCursor); // Default
        } else setCursor(Qt::ArrowCursor);
    }
    update();
}

void Display::mouseReleaseEvent(QMouseEvent* event) {
    if (!current_tool_) return;
    current_tool_->mouseRelease(event->position().x(), event->position().y()); 

    if (auto* selTool = dynamic_cast<SelectionTool*>(current_tool_)) {
        GraphicsObject* selectedObj = selTool->getSelectedObject();
        emit objectSelected(selectedObj); 
    }
    
    update();
}

void Display::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        if (SelectionTool* selectTool = dynamic_cast<SelectionTool*>(current_tool_)) {
            if (GraphicsObject* obj = selectTool->getSelectedObject()) {
                if (stack_) { stack_->push(Action(obj, canvas_->deleteObject(obj))); selectTool->clearSelection(); update(); }
            } 
        }
    }
    else if (event->modifiers() & Qt::ControlModifier) {
        if (SelectionTool* selectTool = dynamic_cast<SelectionTool*>(current_tool_)) selectTool->clearSelection(); 
        if (event->key() == Qt::Key_Z) { stack_->undo(); update(); }
        else if (event->key() == Qt::Key_Y) { stack_->redo(); update(); }
    }
}