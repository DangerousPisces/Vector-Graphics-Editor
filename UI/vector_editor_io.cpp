#include "vector_editor.hpp"
#include <QFileDialog>
#include "IO/parser.hpp"
#include "IO/svg_writer.hpp"

void VectorEditor::newFile() {
    selectTool_.clearSelection();
    canvas_.clear(); 
    stack_.clear(); // Resets both the drawing and the undo history
    currentFilePath_ = ""; 
    display_->update(); // Clears path and triggers redraw
}
void VectorEditor::openFile() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open SVG", "", "SVG Files (*.svg)");
    if (!fileName.isEmpty()) {
        selectTool_.clearSelection();
        canvas_.clear(); stack_.clear();
        Parser::load(fileName.toStdString(), &canvas_); // Reconstructs objects from SVG file
        currentFilePath_ = fileName.toStdString();
        display_->setFixedSize(canvas_.getWidth(), canvas_.getHeight()); // Syncs display to file dimensions
        display_->update();
    }
}
void VectorEditor::saveFile() {
    if (currentFilePath_.empty()) saveAsFile();
    else {
        canvas_.resize(display_->width(), display_->height()); // Updates SVG header dimensions
        Writer::save(&canvas_, currentFilePath_); // Serializes current canvas to disk
    }
}
void VectorEditor::saveAsFile() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save SVG", "", "SVG Files (*.svg)");
    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".svg", Qt::CaseInsensitive)) fileName += ".svg"; // Ensures correct extension
        
        canvas_.resize(display_->width(), display_->height());
        Writer::save(&canvas_, fileName.toStdString());
        currentFilePath_ = fileName.toStdString();
    }
}