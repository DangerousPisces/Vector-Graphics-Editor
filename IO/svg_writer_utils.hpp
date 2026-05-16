#pragma once

#include <string>
#include <vector>

// Added base class include for the new common function
#include "Objects/graphics_object.hpp" 

#include "Objects/rectangle.hpp"
#include "Objects/circle.hpp"
#include "Objects/line.hpp"
#include "Objects/hexagon.hpp"
#include "Objects/freehand_sketch.hpp"
#include "Objects/text.hpp"

namespace WriterUtils {
    std::string writeCommonAttrs(const GraphicsObject* obj);

    std::string writeRect(const Rectangle* rect);
    std::string writeCircle(const Circle* circle);
    std::string writeLine(const Line* line);
    std::string writeHex(const Hexagon* hex);
    std::string writeSketch(const FreeHand* sketch);
    std::string writeText(const Text* text);
}