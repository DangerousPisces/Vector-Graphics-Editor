#include "text.hpp"
#include <string>
#include <QFont>
#include <QFontMetrics>

Text::Text(double x, double y, std::string text, double font_size, 
    int sw, const std::string& s, const std::string& f) 
    : GraphicsObject(x, y, 200.0, 50.0, sw, s, f), text_(text), font_size_(font_size) {}

std::string Text::getText() const { return text_; }
double Text::getFontSize() const { return font_size_; }

void Text::setText(const std::string& text) { text_ = text; }
void Text::setFontSize(double font_size) { font_size_ = font_size; }

void Text::resize(double dw, double dh) {
    double new_h = height_ + dh; // Calculates target height from drag delta
    double new_w = width_ + dw;

    if (new_h < 5.0) new_h = 5.0; // Enforces minimum height for selection visibility
    if (new_w < 5.0) new_w = 5.0;

    if (height_ > 0) {
        font_size_ *=  (new_h / height_); 
    }
    
    setWidth(new_w);
    setHeight(new_h);
}

std::string Text::getType() const { return "text"; }

void Text::fitToContent() {
    QFont font("Arial", font_size_);
    QFontMetrics metrics(font);
    
    double w = metrics.horizontalAdvance(QString::fromStdString(text_));
    double h = metrics.height();
    
    setWidth(2 * w);
    setHeight(5 * h);
}