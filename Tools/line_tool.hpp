#pragma once 

#include "tool.hpp"
#include "Objects/line.hpp"

class LineTool : public Tool {
    private:
        Line* line_;

        double x1_;
        double y1_;

    public:
        explicit LineTool(Canvas* canvas, ObjectStack* stack);

        void mousePress(double x, double y) override;
        void mouseMove(double x, double y) override;
        void mouseRelease(double x, double y) override;
};