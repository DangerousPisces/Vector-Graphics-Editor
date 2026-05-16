#include "svg_writer_utils.hpp" 
#include <sstream>
#include <cmath>
#include <iomanip>

namespace WriterUtils {

    std::string writeCommonAttrs(const GraphicsObject* obj) {
        std::stringstream ss; ss << std::fixed << std::setprecision(2);
        ss << " stroke=\"" << obj->getStroke() << "\" stroke-width=\"" << obj->getStrokeWidth() << "\" fill=\"" << obj->getFill() << "\"";
        return ss.str();
    }

    std::string writeRect(const Rectangle* rect) {
        std::stringstream ss; ss << std::fixed << std::setprecision(2);
        ss << "<rect x=\"" << rect->getX() << "\" y=\"" << rect->getY() << "\" width=\"" << rect->getWidth() << "\" height=\"" << rect->getHeight() 
           << "\" rx=\"" << rect->getRX() << "\" ry=\"" << rect->getRY() << "\"" << writeCommonAttrs(rect) << "/>";
        return ss.str();
    }

    std::string writeCircle(const Circle* circle) {
        std::stringstream ss; ss << std::fixed << std::setprecision(2);
        ss << "<circle cx=\"" << circle->getCenterX() << "\" cy=\"" << circle->getCenterY() << "\" r=\"" << circle->getRadius() 
           << "\"" << writeCommonAttrs(circle) << "/>";
        return ss.str();
    }

    std::string writeLine(const Line* line) {
        std::stringstream ss; ss << std::fixed << std::setprecision(2);
        ss << "<line x1=\"" << line->getX1() << "\" y1=\"" << line->getY1() << "\" x2=\"" << line->getX2() << "\" y2=\"" << line->getY2() 
           << "\"" << writeCommonAttrs(line) << "/>";
        return ss.str();
    }

    std::string writeHex(const Hexagon* hex) {
        std::stringstream ss; ss << std::fixed << std::setprecision(2);
        ss << "<polygon points=\"";
        for (int i = 0; i < 6; ++i) ss << (hex->getCenterX() + hex->getRadius() * cos((M_PI / 3.0) * i)) << "," << (hex->getCenterY() + hex->getRadius() * sin((M_PI / 3.0) * i)) << (i < 5 ? " " : "");
        ss << "\"" << writeCommonAttrs(hex) << "/>";
        return ss.str();
    }

    std::string writeSketch(const FreeHand* sketch) {
        std::stringstream ss; ss << std::fixed << std::setprecision(2);
        const auto& points = sketch->getPoints();
        ss << "<path d=\"" << (points.empty() ? "" : "M " + std::to_string(points[0].first) + " " + std::to_string(points[0].second) + " ");
        for (size_t i = 1; i < points.size(); ++i) ss << "L " << points[i].first << " " << points[i].second << " ";
        ss << "\"" << writeCommonAttrs(sketch) << "/>";
        return ss.str();
    }

    std::string writeText(const Text* text) {
        std::stringstream ss; ss << std::fixed << std::setprecision(2);
        // Serializes text with anchor coordinates, font size, and inner string content
        ss << "<text x=\"" << text->getX() << "\" y=\"" << text->getY() << "\" font-size=\"" << text->getFontSize() << "\"" 
           << writeCommonAttrs(text) << ">" << text->getText() << "</text>";
        return ss.str();
    }
}