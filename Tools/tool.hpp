#pragma once

#include "Core/canvas.hpp"
#include "Core/object_stack.hpp"

class Tool {
protected:
    Canvas* canvas_;
    ObjectStack* stack_;

    int stroke_width_;
    std::string stroke_; 
    std::string fill_;
public:

    explicit Tool(Canvas* canvas, ObjectStack* stack, int sw = 1, const std::string& s = "black", const std::string& f = "none");

    virtual ~Tool() = default;

    virtual void mousePress(double x, double y) = 0;
    virtual void mouseMove(double x, double y) = 0;
    virtual void mouseRelease(double x, double y) = 0;

    void setStrokeWidth(int sw);
    void setStroke(const std::string& s);
    void setFill(const std::string& f);

};