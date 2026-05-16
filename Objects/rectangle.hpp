#pragma once

#include "graphics_object.hpp"
#include <string>

class Rectangle : public GraphicsObject {
private:
    double rx_;
    double ry_;

public:
    Rectangle(double x, double y, double h, double w, double rx = 0.0, double ry = 0.0, int sw = 1, const std::string& s = "black", const std::string& f = "none");

    double getRX() const;
    double getRY() const;

    void setRadius(double rx, double ry);
    void resize(double dw, double dh) override;
    std::string getType() const override;

};