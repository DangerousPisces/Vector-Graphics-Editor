#pragma once

#include "graphics_object.hpp"
#include <string>

class Hexagon : public GraphicsObject {
private:
    double center_x_;
    double center_y_;
    double radius_;

public:
    Hexagon(double cx, double cy, double r, int sw = 1, const std::string& s = "black", const std::string& f = "none");

    double getCenterX() const;
    double getCenterY() const;
    double getRadius() const;

    void setCenter(double cx, double cy);
    void setRadius(double r);

    void move(double dx, double dy) override;
    void resize(double dw, double dh) override;
    std::string getType() const override;

};