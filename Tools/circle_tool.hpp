#pragma once

#include "tool.hpp"
#include "Objects/circle.hpp"

class CircleTool : public Tool {
    private:
        Circle* circle_;

        double center_x_;
        double center_y_;

    public:
        explicit CircleTool(Canvas* canvas, ObjectStack* stack);

        void mousePress(double x, double y) override;
        void mouseMove(double x, double y) override;
        void mouseRelease(double x, double y) override;

};