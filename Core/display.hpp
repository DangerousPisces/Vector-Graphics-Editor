#pragma once

#include <QWidget>
#include <QMouseEvent> 
#include "canvas.hpp"
#include "object_stack.hpp"
#include "Tools/tool.hpp"

class Display : public QWidget {
    Q_OBJECT
private:
    Canvas* canvas_;
    ObjectStack* stack_; 
    Tool* current_tool_ = nullptr;

signals:  
    void objectSelected(GraphicsObject* obj);

public:
    explicit Display(Canvas* canvas, ObjectStack* stack, QWidget* parent = nullptr);

    void setTool(Tool* t);

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;

    void mouseMoveEvent(QMouseEvent* event) override;

    void mouseReleaseEvent(QMouseEvent* event) override;

    void keyPressEvent(QKeyEvent* event) override;

};