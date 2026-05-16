#include "parser_utils.hpp"
#include <sstream>
#include <algorithm>
#include <cmath>
#include "Objects/text.hpp" 
#include "Objects/rectangle.hpp"
#include "Objects/circle.hpp"
#include "Objects/line.hpp"
#include "Objects/hexagon.hpp"
#include "Objects/freehand_sketch.hpp"

namespace ParserUtils {

    std::string getAttr(const std::string& tag, const std::string& key) {
        std::string searchKey = key + "=\"";
        size_t pos = tag.find(searchKey);
        
        while (pos != std::string::npos) {
            // Check if it's a whole word match:
            // It must be at the start of the string OR preceded by a space
            if (pos == 0 || tag[pos - 1] == ' ') {
                size_t start = tag.find('"', pos);
                if (start == std::string::npos) return "";
                size_t end = tag.find('"', start + 1);
                return (end == std::string::npos) ? "" : tag.substr(start + 1, end - start - 1);
            }
            // If partial match (like finding "width" inside "stroke-width"), keep searching
            pos = tag.find(searchKey, pos + 1);
        }
        return "";
    }

    int getInt(const std::string& t, const std::string& k, int d) { std::string v = getAttr(t, k); return v.empty() ? d : std::stoi(v); }
    double getDouble(const std::string& t, const std::string& k, double d) { std::string v = getAttr(t, k); return v.empty() ? d : std::stod(v); }
    std::string getStr(const std::string& t, const std::string& k, const std::string& d) { std::string v = getAttr(t, k); return v.empty() ? d : v; }

    struct Style { std::string stroke, fill; int sw; };
    Style getCommonStyle(const std::string& t) { return {getStr(t, "stroke", "black"), getStr(t, "fill", "transparent"), getInt(t, "stroke-width", 1)}; }

    GraphicsObject* parseRect(const std::string& t) {
        Style s = getCommonStyle(t); // Retrieves shared SVG styling attributes
        return new Rectangle(getDouble(t,"x",0), getDouble(t,"y",0), getDouble(t,"width",0), getDouble(t,"height",0), getDouble(t,"rx",0), getDouble(t,"ry",0), s.sw, s.stroke, s.fill);
    }

    GraphicsObject* parseCircle(const std::string& t) {
        Style s = getCommonStyle(t);
        return new Circle(getDouble(t,"cx",0), getDouble(t,"cy",0), getDouble(t,"r",0), s.sw, s.stroke, s.fill);
    }

    GraphicsObject* parseLine(const std::string& t) {
        Style s = getCommonStyle(t);
        return new Line(getDouble(t,"x1",0), getDouble(t,"y1",0), getDouble(t,"x2",0), getDouble(t,"y2",0), s.sw, s.stroke, s.fill);
    }

    GraphicsObject* parseHex(const std::string& t) {
        std::string points = getAttr(t, "points"); std::replace(points.begin(), points.end(), ',', ' '); // Normalizes coordinate separators
        std::stringstream ss(points); double x, y, cx=0, cy=0; std::vector<std::pair<double, double>> pp;
        while (ss >> x >> y) pp.push_back({x, y});
        if (pp.size() < 6) return nullptr;
        for (int i=0; i<6; i++) { cx+=pp[i].first; cy+=pp[i].second; } // Sums points to find geometric center
        Style s = getCommonStyle(t);
        return new Hexagon(cx/6.0, cy/6.0, std::hypot(pp[0].first - cx/6.0, pp[0].second - cy/6.0), s.sw, s.stroke, s.fill); // Reconstructs radial hexagon
    }

    GraphicsObject* parseSketch(const std::string& t) {
        std::string points = getAttr(t, "d"); std::replace(points.begin(), points.end(), 'M', ' '); std::replace(points.begin(), points.end(), 'L', ' ');
        std::stringstream ss(points); double x, y; std::vector<std::pair<double, double>> pp;
        while (ss >> x >> y) pp.push_back({x, y});
        if (pp.empty()) return nullptr;
        Style s = getCommonStyle(t);
        FreeHand* sketch = new FreeHand(pp[0].first, pp[0].second, s.sw, s.stroke, s.fill); 
        for (size_t i=1; i<pp.size(); ++i) sketch->addPoint(pp[i].first, pp[i].second); // Rebuilds polyline point by point
        return sketch;
    }

    GraphicsObject* parseText(const std::string& t) {
        // The content is handled in parser.cpp.
        Style s = getCommonStyle(t);
        return new Text(getDouble(t,"x",0), getDouble(t,"y",0), "", getDouble(t,"font-size",12), s.sw, s.stroke, s.fill);
    }
}