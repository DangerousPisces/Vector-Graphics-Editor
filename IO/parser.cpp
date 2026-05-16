#include "parser.hpp"
#include "parser_utils.hpp" 
#include <fstream>
#include <sstream>
#include <iostream>

#include <Objects/text.hpp> 

void Parser::load(const std::string& filename, Canvas* canvas) {
    std::ifstream file(filename);
    std::stringstream buffer;
    buffer << file.rdbuf(); // Reads entire file into stream buffer
    std::string s = buffer.str(); // Converts buffer to string for pattern searching

    size_t start = 0;

    // Iterates through string to find every SVG tag starting with '<'
    while ((start = s.find('<', start)) != std::string::npos) {
        size_t end = s.find('>', start + 1); // Locates the closing bracket of the current tag
        if (end == std::string::npos) break;
    
        std::string tag = s.substr(start + 1, end - (start + 1)); // Extracts the raw tag content
        
        size_t spacePos = tag.find(' ');
        std::string tagName = (spacePos == std::string::npos) ? tag : tag.substr(0, spacePos);

        GraphicsObject* obj = nullptr;

        if (tagName == "svg") {
             double w = ParserUtils::getDouble(tag, "width", 800.0);
             double h = ParserUtils::getDouble(tag, "height", 600.0);
             canvas->resize(w, h); // Adjusts canvas dimensions to match the file header
        }
        else if (tagName == "rect")    obj = ParserUtils::parseRect(tag);
        else if (tagName == "circle")  obj = ParserUtils::parseCircle(tag);
        else if (tagName == "line")    obj = ParserUtils::parseLine(tag);
        else if (tagName == "polygon") obj = ParserUtils::parseHex(tag);
        else if (tagName == "path")    obj = ParserUtils::parseSketch(tag);
        
        else if (tagName == "text") {
            obj = ParserUtils::parseText(tag); // Instantiates Text object with coordinate/font attributes
            
            size_t contentStart = end + 1;
            size_t contentEnd = s.find("</text>", contentStart); // Locates the ending tag for the text element
            
            if (contentEnd != std::string::npos) {
                std::string textContent = s.substr(contentStart, contentEnd - contentStart);
                
                Text* textObj = dynamic_cast<Text*>(obj);
                if (textObj) {
                    textObj->setText(textContent);

                    textObj->fitToContent();
                }
                
                end = s.find('>', contentEnd); // Moves search pointer past the closing tag
            }
        }
        
        if (obj) {
            canvas->addObject(std::unique_ptr<GraphicsObject>(obj)); // Hands ownership of the new object to the Canvas
        }

        start = end + 1; // Resumes searching for the next tag in the file
    }
}