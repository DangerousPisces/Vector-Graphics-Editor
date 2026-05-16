#include "vector_editor.hpp"
#include "Objects/rectangle.hpp"

void VectorEditor::updateStyles() {
    int w = widthSpinner_->value();
    double rx = static_cast<double>(rxSpinner_->value());
    double ry = static_cast<double>(rySpinner_->value());

    std::string s = strokeCombo_->currentText().toStdString(); std::string f = fillCombo_->currentText().toStdString();

    GraphicsObject* selObj = selectTool_.getSelectedObject();

    if (selObj) {
        std::string oldS = selObj->getStroke(); 
        std::string oldF = selObj->getFill(); // Capture OLD state
        int oldW = selObj->getStrokeWidth();
        if (oldS != s || oldF != f || oldW != w) {
            stack_.push(Action(selObj, oldS, s, oldF, f, oldW, w)); // Only push if something actually changed to avoid spamming the stack
        }
        //Apply the NEW state
        selObj->setStroke(s); 
        selObj->setFill(f); 
        selObj->setStrokeWidth(w); 

        if (auto* rect = dynamic_cast<Rectangle*>(selObj)) {
            rect->setRadius(rx, ry); 
        }
    }

    // Propagates UI style settings to all available drawing tools
    rectTool_.setStrokeWidth(w); rectTool_.setStroke(s); rectTool_.setFill(f); circleTool_.setStrokeWidth(w); circleTool_.setStroke(s); circleTool_.setFill(f);
    hexTool_.setStrokeWidth(w); hexTool_.setStroke(s); hexTool_.setFill(f); lineTool_.setStrokeWidth(w); lineTool_.setStroke(s); lineTool_.setFill(f);
    sketchTool_.setStrokeWidth(w); sketchTool_.setStroke(s); sketchTool_.setFill(f); textTool_.setStrokeWidth(w); textTool_.setStroke(s); textTool_.setFill(f);

    // Applies styles immediately if an object is currently selected
    selectTool_.setSelectionStrokeWidth(w); selectTool_.setSelectionStroke(s); selectTool_.setSelectionFill(f);
    display_->update();
}

void VectorEditor::syncUIToObject(GraphicsObject* obj) {
    if (!obj) return;
    
    strokeCombo_->blockSignals(true);
    fillCombo_->blockSignals(true);
    widthSpinner_->blockSignals(true);
    rxSpinner_->blockSignals(true);
    rySpinner_->blockSignals(true); 

    // Update UI to match the selected object
    strokeCombo_->setCurrentText(QString::fromStdString(obj->getStroke()));
    fillCombo_->setCurrentText(QString::fromStdString(obj->getFill()));
    widthSpinner_->setValue(obj->getStrokeWidth());

    if (auto* rect = dynamic_cast<Rectangle*>(obj)) {
        // If it's a rectangle, enable spinners and show values
        rxSpinner_->setEnabled(true);
        rySpinner_->setEnabled(true);
        rxSpinner_->setValue(static_cast<int>(rect->getRX()));
        rySpinner_->setValue(static_cast<int>(rect->getRY()));
    } else {
        // If it's a Line/Circle, disable them
        rxSpinner_->setEnabled(false);
        rySpinner_->setEnabled(false);
        rxSpinner_->setValue(0);
        rySpinner_->setValue(0);
    }

    // Unblock signals so user interaction works again
    strokeCombo_->blockSignals(false);
    fillCombo_->blockSignals(false);
    widthSpinner_->blockSignals(false);
    rxSpinner_->blockSignals(false);
    rySpinner_->blockSignals(false);
}