#pragma once

#include <memory>
#include "Objects/graphics_object.hpp"

class ObjectCopier {
    public:
        static std::unique_ptr<GraphicsObject> copy(const GraphicsObject* obj);

    private:
        static void applyCommonAttributes(const GraphicsObject* src, GraphicsObject* dest);
};