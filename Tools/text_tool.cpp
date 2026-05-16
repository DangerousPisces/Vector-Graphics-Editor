#include "text_tool.hpp"
#include <QInputDialog>
#include <cmath>
#include <algorithm>

TextTool::TextTool(Canvas* canvas, ObjectStack* stack) 
    : Tool(canvas, stack), text_box_(nullptr), start_x_(0.0), start_y_(0.0) {}

void TextTool::mousePress(double x, double y) {
    start_x_ = x; 
    start_y_ = y;

    // Creates text object with zero dimensions to be expanded by dragging
    auto new_text_block = std::make_unique<Text>(x, y, "", 20.0, stroke_width_, stroke_, fill_);

    text_box_ = new_text_block.get();

    text_box_->setWidth(0.0);
    text_box_->setHeight(0.0);

    canvas_->addObject(std::move(new_text_block));
}

void TextTool::mouseMove(double x, double y) {

    if (text_box_ == nullptr) {
        return; 
    }

    double nx = std::min(start_x_, x); 
    double ny = std::min(start_y_, y);

    double nw = std::abs(x - start_x_);
    double nh = std::abs(y - start_y_);

    text_box_->setCoords(nx, ny);
    text_box_->setWidth(nw); 
    text_box_->setHeight(nh);
}

void TextTool::mouseRelease(double x, double y) {
    if (text_box_) {
        if (text_box_->getWidth() < 20.0 && text_box_->getHeight() < 20.0) {
           canvas_->deleteObject(text_box_); 
           text_box_ = nullptr; 
           return;
        }

        bool ok;
        // Triggers native dialog to capture user string input
        QString content = QInputDialog::getText(nullptr, "Text Tool", "Enter Text:", QLineEdit::Normal, "", &ok);

        if (ok && !content.isEmpty()) {
            text_box_->setText(content.toStdString()); 
            if (stack_) {
                stack_->push(Action(text_box_)); // Records the final text object for Undo
            }
        }
        else {
            canvas_->deleteObject(text_box_); // Cleanup if the user cancels or leaves text empty
        }
        
        text_box_ = nullptr; 
    }
}
