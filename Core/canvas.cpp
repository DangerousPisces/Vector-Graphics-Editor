#include "canvas.hpp"

void Canvas::addObject(std::unique_ptr<GraphicsObject> obj) {
    if (obj) {
        objects_.push_back(std::move(obj)); // Transfers unique ownership to the master list
    }
}

std::unique_ptr<GraphicsObject> Canvas::deleteObject(GraphicsObject* obj) {
    for (auto it = objects_.begin(); it != objects_.end(); ++it) {
        if (it->get() == obj) {
            std::unique_ptr<GraphicsObject> removed_obj = std::move(*it); // Extracts ownership from the vector
            objects_.erase(it); // Removes the now-empty slot from the list
            return removed_obj; // Returns pointer to the caller (useful for Undo/Redo stack)
        }
    }
    return nullptr;
}

const std::vector<std::unique_ptr<GraphicsObject>>& Canvas::getObjects() const {
    return objects_; // Provides read-only access to the drawing elements
}

double Canvas::getWidth() const { return width_; } 
double Canvas::getHeight() const { return height_; }

void Canvas::resize(double w, double h) { width_ = w; height_ = h; } // Updates canvas bounds for SVG export

void Canvas::clear() {
    objects_.clear(); // Deletes all objects and frees associated memory
}