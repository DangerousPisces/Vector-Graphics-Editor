#include "object_copier.hpp"

#include "Objects/rectangle.hpp"
#include "Objects/circle.hpp"
#include "Objects/line.hpp"
#include "Objects/hexagon.hpp"
#include "Objects/text.hpp"
#include "Objects/freehand_sketch.hpp"

void ObjectCopier::applyCommonAttributes(const GraphicsObject* src, GraphicsObject* dest) {
    dest->setStroke(src->getStroke());
    dest->setStrokeWidth(src->getStrokeWidth());
    dest->setFill(src->getFill());
}

std::unique_ptr<GraphicsObject> ObjectCopier::copy(const GraphicsObject* obj) {
    if (!obj) return nullptr;

    std::unique_ptr<GraphicsObject> newObj = nullptr;
    std::string type = obj->getType();

    // Type-specific deep copy logic to ensure independent object instances
    if (type == "rect") {
        const Rectangle* r = static_cast<const Rectangle*>(obj);
        newObj = std::make_unique<Rectangle>(r->getX(), r->getY(), r->getWidth(), r->getHeight(), r->getRX(), r->getRY());
    }
    else if (type == "circle") {
        const Circle* c = static_cast<const Circle*>(obj);
        newObj = std::make_unique<Circle>(c->getCenterX(), c->getCenterY(), c->getRadius());
    }
    else if (type == "line") {
        const Line* l = static_cast<const Line*>(obj);
        newObj = std::make_unique<Line>(l->getX1(), l->getY1(), l->getX2(), l->getY2());
    }
    else if (type == "hex") {
        const Hexagon* h = static_cast<const Hexagon*>(obj);
        newObj = std::make_unique<Hexagon>(h->getCenterX(), h->getCenterY(), h->getRadius());
    }
    else if (type == "text") {
        const Text* t = static_cast<const Text*>(obj);
        auto txt = std::make_unique<Text>(t->getX(), t->getY(), t->getText(), t->getFontSize());
        txt->setWidth(t->getWidth()); txt->setHeight(t->getHeight());
        newObj = std::move(txt);
    }
    else if (type == "sketch") {
        const FreeHand* s = static_cast<const FreeHand*>(obj);
        auto sk = std::make_unique<FreeHand>(s->getX(), s->getY());
        const auto& points = s->getPoints();

        for (size_t i = 1; i < points.size(); ++i) {
            sk->addPoint(points[i].first, points[i].second);
        }
        newObj = std::move(sk);
    }

    if (newObj) {
        applyCommonAttributes(obj, newObj.get()); // Clones styling after geometry is set
    }

    return newObj;
}