#pragma once

#include "graphics_object.hpp"
#include <string>

class Line : public GraphicsObject {
private:
    double x1_;
    double y1_;
    double x2_;
    double y2_;

public:
    Line(double x1, double y1, double x2, double y2, int sw = 1,  const std::string& s = "black", const std::string& f = "none");

    double getX1() const;
    double getY1() const;
    double getX2() const;
    double getY2() const;

    void setCoordsL(double x1, double y1);
    void setCoordsR(double x2, double y2);

    void move(double dx, double dy) override;
    void resize(double dw, double dh) override;
    bool contains(double x, double y) const override;
    std::string getType() const override;

};