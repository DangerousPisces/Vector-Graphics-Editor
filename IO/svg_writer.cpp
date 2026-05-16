#include "svg_writer.hpp"
#include "svg_writer_utils.hpp" 
#include <fstream>
#include <iostream>

namespace Writer {

    void save(const Canvas* canvas, const std::string& filename) {
        std::ofstream file(filename);
        
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
            return;
        }

        // Writes the SVG root element with canvas dimensions and namespace
        file << "<svg width=\"" << canvas->getWidth() << "\" height=\"" << canvas->getHeight() 
             << "\" xmlns=\"http://www.w3.org/2000/svg\">\n";

        const auto& objects = canvas->getObjects(); // Retrieves the list of shapes from the canvas
        
        for (const auto& obj : objects) {
            std::string svgTag = "";
            
            // Dispatches to specific utility functions based on object type identifier
            if (obj->getType() == "rect") {
                svgTag = WriterUtils::writeRect(static_cast<const Rectangle*>(obj.get()));
            }
            else if (obj->getType() == "circle") {
                svgTag = WriterUtils::writeCircle(static_cast<const Circle*>(obj.get()));
            }
            else if (obj->getType() == "line") {
                svgTag = WriterUtils::writeLine(static_cast<const Line*>(obj.get()));
            }
            else if (obj->getType() == "hex") {
                svgTag = WriterUtils::writeHex(static_cast<const Hexagon*>(obj.get()));
            }
            else if (obj->getType() == "sketch") {
                svgTag = WriterUtils::writeSketch(static_cast<const FreeHand*>(obj.get()));
            }
            else if (obj->getType() == "text") {
                svgTag = WriterUtils::writeText(static_cast<const Text*>(obj.get()));
            }

            if (!svgTag.empty()) {
                file << "    " << svgTag << "\n";
            }
        }

        file << "</svg>";
        
        file.close();
    }
}