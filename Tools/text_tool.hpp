#pragma once

#include "tool.hpp"
#include "Objects/text.hpp"

class TextTool : public Tool {
    private:
        Text* text_box_;

        double start_x_;
        double start_y_;

    public:
        explicit TextTool(Canvas* canvas, ObjectStack* stack);

        void mousePress(double x, double y) override;
        void mouseMove(double x, double y) override;
        void mouseRelease(double x, double y) override;
        void fitToContent();
};