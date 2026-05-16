#pragma once 

#include "tool.hpp"
#include "Objects/freehand_sketch.hpp"

class FreeHandTool : public Tool {
    private:
        FreeHand* free_hand_;
        
    public:
        explicit FreeHandTool(Canvas* canvas, ObjectStack* stack);

        void mousePress(double x, double y) override;
        void mouseMove(double x, double y) override;
        void mouseRelease(double x, double y) override;
};