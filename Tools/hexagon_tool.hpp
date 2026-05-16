#pragma once 

#include "tool.hpp"
#include "Objects/hexagon.hpp"

class HexagonTool : public Tool {
    private:
        Hexagon* hex_;

        double center_x_;
        double center_y_;    
        
    public:
        explicit HexagonTool(Canvas* canvas, ObjectStack* stack);

        void mousePress(double x, double y) override;
        void mouseMove(double x, double y) override;
        void mouseRelease(double x, double y) override;
};