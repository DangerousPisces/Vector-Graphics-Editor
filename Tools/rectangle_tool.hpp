#pragma once

#include "tool.hpp"
#include "Objects/rectangle.hpp"

class RectangleTool : public Tool {
    private:
        Rectangle* rect_;

        double start_x_;
        double start_y_;

    public:
        explicit RectangleTool(Canvas* canvas, ObjectStack* stack);

        void mousePress(double x, double y) override;
        void mouseMove(double x, double y) override;
        void mouseRelease(double x, double y) override;

};