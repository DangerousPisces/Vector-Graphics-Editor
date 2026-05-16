#pragma once

#include "graphics_object.hpp"
#include <string>
#include <vector>
#include <utility>

class FreeHand : public GraphicsObject {
private:
    std::vector<std::pair<double, double>> points_;

public:
    FreeHand(double x, double y, int sw = 1, const std::string& s = "black", const std::string& f = "none");

    void addPoint(double x, double y);

    const std::vector<std::pair<double, double>>& getPoints() const;

    void move(double dx, double dy) override;
    void resize(double dw, double dh) override;
    bool contains(double x, double y) const override;
    std::string getType() const override;
};