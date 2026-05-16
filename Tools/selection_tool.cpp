#include "selection_tool.hpp"
#include <cmath>

SelectionTool::SelectionTool(Canvas* canvas, ObjectStack* stack) 
    : Tool(canvas, stack), x_(0.0), y_(0.0), obj_(nullptr) {}

void SelectionTool::mousePress(double x, double y) {
    x_ = x; y_ = y;
    start_x_ = x; start_y_ = y;

    if (obj_) {
        // Calculates bottom-right corner for resize handle detection
        double cornerX = obj_->getX() + obj_->getWidth();
        double cornerY = obj_->getY() + obj_->getHeight();

        double dist = std::hypot(x - cornerX, y - cornerY);

        if (dist < 10.0) { // 10-pixel radius for the resize handle "hit zone"
            mode_ = Mode::RESIZE;

            start_width_ = obj_->getWidth(); start_height_ = obj_->getHeight();
            
            return;
        }
    }

    obj_ = nullptr;

    auto& objects = canvas_->getObjects();
    // Iterates backward (rbegin) to select the top-most object at the click point
    for (auto it = objects.rbegin(); it != objects.rend(); ++it) {
        if ((*it)->contains(x, y)) {
            obj_ = it->get();
            break;
        }
    }

    if (obj_) {
        mode_ = Mode::MOVE;
    }
    else {
        mode_ = Mode::NONE;
    }
}

void SelectionTool::mouseMove(double x, double y) {
    if (obj_ == nullptr) {
        return; 
    }

    double dx = x - x_;
    double dy = y - y_;

    if (mode_ == Mode::MOVE) {
        obj_->move(dx, dy); // Updates object position by mouse displacement

    }
    else if (mode_ == Mode::RESIZE) {
        obj_->resize(dx, dy);
    }

    x_ = x; y_ = y; // Updates last known mouse position for next delta calculation
}

void SelectionTool::mouseRelease(double x, double y) {
    if (obj_ && stack_) {

        if (mode_ == Mode::MOVE) {
            double delta_x = x - start_x_;
            double delta_y = y - start_y_;
    
            double dist = std::hypot(delta_x, delta_y);
            
            if (dist > 2.0) { 
                stack_->push(Action(ActionType::MOVE, obj_, delta_x, delta_y));
            }
        }
        else if (mode_ == Mode::RESIZE) {
            
            double dw = obj_->getWidth() - start_width_;
            double dh = obj_->getHeight() - start_height_;

            if (dw != 0.0 || dh != 0.0) {

                stack_->push(Action(ActionType::RESIZE, obj_, dw, dh));
            }

        }
    }

    mode_ = Mode::NONE;
}

GraphicsObject* SelectionTool::getSelectedObject() const {
    return obj_;
}

void SelectionTool::clearSelection() {
    obj_ = nullptr;
}

void SelectionTool::draw(QPainter& painter) {
    if (obj_) {
        double x = obj_->getX();
        double y = obj_->getY();
        double w = obj_->getWidth();
        double h = obj_->getHeight();

        QPen borderPen(Qt::blue, 1, Qt::DashLine);
        painter.setPen(borderPen);
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(QRectF(x, y, w, h)); // Draws dashed bounding box around selection

        QPen handlePen(Qt::black, 1, Qt::SolidLine);
        painter.setPen(handlePen);
        painter.setBrush(Qt::white);
        
        double handleSize = 6.0;
        painter.drawRect(QRectF(x + w - handleSize/2.0, y + h - handleSize/2.0, handleSize, handleSize)); // Draws the resize handle
    }
}

// Setters for modifying selected object properties in real-time
void SelectionTool::setSelectionStrokeWidth(int width) {
    if (obj_) {
        obj_->setStrokeWidth(width);
    }
}

void SelectionTool::setSelectionStroke(const std::string& color) {
    if (obj_) {
        obj_->setStroke(color);
    }
}

void SelectionTool::setSelectionFill(const std::string& color) {
    if (obj_) {
        obj_->setFill(color);
    }
}