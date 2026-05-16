#pragma once

#include "Objects/graphics_object.hpp"
#include "canvas.hpp"
#include <vector>
#include <utility> 
#include <memory>

// Identifiers for different types of user operations
enum class ActionType {
    MOVE,
    DRAW,
    DELETE,
    RESIZE,
    STYLE
};

// Represents a single undoable/redoable operation
struct Action {
    ActionType type;      
    GraphicsObject* shape; // Pointer to the object involved in the action
    std::unique_ptr<GraphicsObject> removed_shape; // Stores ownership if the object is deleted
    
    // Style Data 
    std::string old_stroke, new_stroke;
    std::string old_fill, new_fill;
    int old_stroke_width, new_stroke_width;

    double dx, dy;

    Action(ActionType t, GraphicsObject* s, double d1, double d2) 
        : type(t), shape(s), removed_shape(nullptr), dx(d1), dy(d2) {}
    
    Action(GraphicsObject* s) 
        : type(ActionType::DRAW), shape(s), removed_shape(nullptr), dx(0.0), dy(0.0) {}

    Action(GraphicsObject* s, std::unique_ptr<GraphicsObject> deleted_shape) 
        : type(ActionType::DELETE), shape(s), removed_shape(std::move(deleted_shape)), dx(0.0), dy(0.0) {}

    Action(GraphicsObject* s, 
        std::string os, std::string ns, 
        std::string of, std::string nf, 
        int ow, int nw)
        : type(ActionType::STYLE), shape(s), removed_shape(nullptr), dx(0), dy(0),
        old_stroke(os), new_stroke(ns),
        old_fill(of), new_fill(nf),
        old_stroke_width(ow), new_stroke_width(nw) {}
};

class ObjectStack {
private:
    std::vector<Action> undo_stack_;
    std::vector<Action> redo_stack_;
    Canvas* canvas_;

public:
    explicit ObjectStack(Canvas* canvas);

    // Explicitly disable copying to prevent unique_ptr double-free issues
    ObjectStack(const ObjectStack&) = delete;
    ObjectStack& operator=(const ObjectStack&) = delete;

    void push(Action action); // Adds action to history and clears redo stack
 
    void undo(); // Reverses the last action in the undo stack

    void redo(); // Re-applies the last undone action

    void clear(); // Wipes all history
};