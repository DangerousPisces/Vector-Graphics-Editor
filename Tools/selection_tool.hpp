#pragma once

#include "tool.hpp"
#include <QPainter>

enum class Mode {
    NONE,
    MOVE,
    RESIZE
};

class SelectionTool : public Tool {
    private:
        Mode mode_ = Mode::NONE;

        double x_; double y_;
        double start_x_; double start_y_;

        double start_width_; double start_height_;

        GraphicsObject* obj_;

    public:
        explicit SelectionTool(Canvas* canvas, ObjectStack* stack);

        void mousePress(double x, double y) override;
        void mouseMove(double x, double y) override;
        void mouseRelease(double x, double y) override;

        void draw(QPainter& painter);

        GraphicsObject* getSelectedObject() const;
        void clearSelection();

        void setSelectionStrokeWidth(int width);
        void setSelectionStroke(const std::string& color);
        void setSelectionFill(const std::string& color);

};