#pragma once

#include <vector>
#include <memory>
#include "Objects/graphics_object.hpp"

class Canvas {
    private:
        std::vector<std::unique_ptr<GraphicsObject>> objects_;
        double width_ = 1200.0; 
        double height_ = 1000.0; 

    public:
        Canvas() = default;

        Canvas(const Canvas&) = delete;
        Canvas& operator=(const Canvas&) = delete;

        ~Canvas() = default;

        void addObject(std::unique_ptr<GraphicsObject> obj);

        std::unique_ptr<GraphicsObject> deleteObject(GraphicsObject* obj); 

        const std::vector<std::unique_ptr<GraphicsObject>>& getObjects() const;

        double getWidth() const;  
        double getHeight() const; 

        void resize(double w, double h); 

        void clear();
};