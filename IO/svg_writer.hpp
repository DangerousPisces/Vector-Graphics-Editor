#pragma once

#include <string>
#include "Core/canvas.hpp" 

namespace Writer {
    void save(const Canvas* canvas, const std::string& filename);
}