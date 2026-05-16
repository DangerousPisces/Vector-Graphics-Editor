#pragma once

#include <string>
#include <vector>
#include "Objects/graphics_object.hpp" 

namespace ParserUtils {
    std::string getAttr(const std::string& tag, const std::string& key);
    int getInt(const std::string& tag, const std::string& key, int defaultVal = 0);
    double getDouble(const std::string& tag, const std::string& key, double defaultVal = 0.0);
    std::string getStr(const std::string& tag, const std::string& key, const std::string& defaultVal);

    GraphicsObject* parseRect(const std::string& tag);
    GraphicsObject* parseCircle(const std::string& tag);
    GraphicsObject* parseLine(const std::string& tag);
    GraphicsObject* parseHex(const std::string& tag);
    GraphicsObject* parseSketch(const std::string& tag);
    GraphicsObject* parseText(const std::string& tag);
}