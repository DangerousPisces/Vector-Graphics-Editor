#pragma once 

#include <string>

class GraphicsObject {
    protected:
        double x_; 
        double y_;
        double height_;
        double width_;
        int stroke_width_;
        std::string stroke_; 
        std::string fill_;

    public:
        GraphicsObject(double x, double y, double w, double h, int sw = 1, const std::string& s = "black", const std::string& f = "none");

        virtual ~GraphicsObject();

        double getX() const;
        double getY() const;

        double getHeight() const;
        double getWidth() const;
        int getStrokeWidth() const;
        const std::string& getStroke() const;
        const std::string& getFill() const;
        
        void setCoords(double x, double y);
        void setHeight(double h);
        void setWidth(double w);
        void setStrokeWidth(int sw);
        void setStroke(const std::string& s);
        void setFill(const std::string& f);
        
        virtual void move(double dx, double dy); // Shifts object by relative offset
        virtual bool contains(double x, double y) const; // Checks if point is inside shape
        virtual void resize(double dw, double dh) = 0; // Adjusts size based on mouse drag
        virtual std::string getType() const = 0;
};