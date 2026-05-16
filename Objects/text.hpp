#pragma once

#include "graphics_object.hpp"
#include <string>

class Text : public GraphicsObject {

private:
    std::string text_;
    double font_size_;

public:
    Text(double x, double y, std::string text, double font_size, int sw = 1, const std::string& s = "black", const std::string& f = "none");

    std::string getText() const;
    double getFontSize() const;

    void setText(const std::string& text);
    void setFontSize(double size);

    void resize(double dw, double dh) override;
    std::string getType() const override;
    void fitToContent();
};