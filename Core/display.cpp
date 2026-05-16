#include "display.hpp"
#include <cmath>              
#include <QPainter>
#include <QPolygon>   
#include <QKeyEvent>      
#include <Objects/rectangle.hpp>
#include <Objects/circle.hpp>
#include <Objects/line.hpp>
#include <Objects/hexagon.hpp>
#include <Objects/freehand_sketch.hpp>
#include <Objects/text.hpp>
#include "Tools/selection_tool.hpp"

Display::Display(Canvas *canvas, ObjectStack* stack ,QWidget* parent) : QWidget(parent), canvas_(canvas), stack_(stack) { 
    
    if (canvas_) {
        setFixedSize(canvas_->getWidth(), canvas_->getHeight());
    } else {
        resize(800, 600);
    }
    setFocusPolicy(Qt::StrongFocus); setMouseTracking(true); 
}
// Enables the widget to receive keyboard events
void Display::paintEvent(QPaintEvent* event) {
    QPainter painter(this); 
    painter.setRenderHint(QPainter::Antialiasing); // Smooths out jagged edges on shapes
    painter.fillRect(this->rect(), Qt::white); 
    if (!canvas_) return;
    const auto& objects = canvas_->getObjects();

    for (const auto& obj : objects) {
        if (obj->getStroke() == "none") painter.setPen(Qt::NoPen); // Sets Pen (borders) based on object style
        else { QColor color(QString::fromStdString(obj->getStroke())); painter.setPen(QPen(color, obj->getStrokeWidth())); }

        if (obj->getFill() == "none") painter.setBrush(Qt::NoBrush); // Sets Brush (interiors) based on object style
        else { QColor color(QString::fromStdString(obj->getFill())); painter.setBrush(color); }

        if (obj->getType() == "rect") {
            const Rectangle* rectObj = static_cast<const Rectangle*>(obj.get());
            painter.drawRoundedRect(rectObj->getX(), rectObj->getY(), rectObj->getWidth(), rectObj->getHeight(), rectObj->getRX(), rectObj->getRY());
        }
        else if (obj->getType() == "circle") painter.drawEllipse(obj->getX(), obj->getY(), obj->getWidth(), obj->getHeight());
        else if (obj->getType() == "line") {
            const Line* lineObj = static_cast<const Line*>(obj.get());
            painter.drawLine(lineObj->getX1(), lineObj->getY1(), lineObj->getX2(), lineObj->getY2());
        }
        else if (obj->getType() == "hex") {
            const Hexagon* hex = static_cast<const Hexagon*>(obj.get());
            QPolygonF poly; // Reconstructs hexagon vertices for Qt polygon drawing
            for (int i = 0; i < 6; ++i) poly << QPointF(hex->getCenterX() + hex->getRadius() * cos((M_PI / 3.0) * i), hex->getCenterY() + hex->getRadius() * sin((M_PI / 3.0) * i));
            painter.drawPolygon(poly);
        }
        else if (obj->getType() == "sketch") {
            const FreeHand* sketch = static_cast<const FreeHand*>(obj.get()); const auto& points = sketch->getPoints();
            if (points.size() < 2 && !points.empty()) painter.drawPoint(points[0].first, points[0].second);
            else if (points.size() >= 2) for (int i = 0; i < points.size() - 1; i++) painter.drawLine(points[i].first, points[i].second, points[i+1].first, points[i+1].second);
        }
        else if (obj->getType() == "text") {
            const Text* textObj = static_cast<const Text*>(obj.get());
            painter.setFont(QFont("Arial", textObj->getFontSize()));
            QRect rect(textObj->getX(), textObj->getY(), textObj->getWidth(), textObj->getHeight());
            if (textObj->getText().empty()) { // Draws dashed placeholder for empty text boxes
                QPen originalPen = painter.pen(); painter.setPen(QPen(Qt::gray, 1, Qt::DashLine)); painter.setBrush(Qt::NoBrush);
                painter.drawRect(rect); painter.setPen(originalPen); // Restore the user's color pen
            }
            painter.drawText(rect, Qt::AlignCenter | Qt::TextWordWrap, QString::fromStdString(textObj->getText()));
        }
    }
    if (current_tool_) if (SelectionTool* selTool = dynamic_cast<SelectionTool*>(current_tool_)) selTool->draw(painter); // Renders selection overlays (dashed boxes/handles) if SelectionTool is active
}

void Display::setTool(Tool* t) { 
    current_tool_ = t; 
}