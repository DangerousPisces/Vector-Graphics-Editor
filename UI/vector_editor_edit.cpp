#include "vector_editor.hpp"
#include "Core/object_copier.hpp"

void VectorEditor::undo() {
    selectTool_.clearSelection(); 
    stack_.undo(); 
    display_->update(); // Clears focus before reversing action
}

void VectorEditor::redo() {
    selectTool_.clearSelection(); 
    stack_.redo(); 
    display_->update(); // Clears focus before re-applying action
}

void VectorEditor::copy() {
    GraphicsObject* selObj = selectTool_.getSelectedObject();
    if (selObj) clipboard_ = ObjectCopier::copy(selObj); // Stores a deep copy of the selected shape
}

void VectorEditor::paste() {
    if (clipboard_) {
        auto newObj = ObjectCopier::copy(clipboard_.get()); // Clones clipboard contents into a new instance
        if (newObj) {
            newObj->move(10, 10); // Offsets copy so it doesn't perfectly overlap the original
            GraphicsObject* rawPtr = newObj.get();
            canvas_.addObject(std::move(newObj)); // Hands ownership to canvas
            stack_.push(Action(rawPtr)); // Records paste as a "Draw" action for undo
            display_->update();
        }
    }
}

void VectorEditor::cut() {
    GraphicsObject* selObj = selectTool_.getSelectedObject(); 
    if (selObj) {
        clipboard_ = ObjectCopier::copy(selObj); // Copies to clipboard first
        std::unique_ptr<GraphicsObject> removed = canvas_.deleteObject(selObj); // Removes from active canvas
        selectTool_.clearSelection();
        stack_.push(Action(selObj, std::move(removed))); // Stores deletion in undo stack
        display_->update();
    }
}
