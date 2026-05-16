#pragma once

#include <QMainWindow>
#include <QAction>
#include <QMenu>
#include <QPushButton>
#include <QSpinBox>
#include <QScrollArea>
#include <QComboBox>
#include <QLabel>
#include <memory>

#include "Core/canvas.hpp"
#include "Core/display.hpp"
#include "Core/object_stack.hpp"
#include "Tools/rectangle_tool.hpp"
#include "Tools/circle_tool.hpp"
#include "Tools/line_tool.hpp"
#include "Tools/hexagon_tool.hpp"
#include "Tools/freehand_tool.hpp"
#include "Tools/selection_tool.hpp"
#include "Tools/text_tool.hpp"

class VectorEditor : public QMainWindow {
    Q_OBJECT

public:
    explicit VectorEditor(QWidget *parent = nullptr);
    ~VectorEditor();

private slots:
    // Implemented in vector_editor_logic.cpp
    void newFile();
    void openFile();
    void saveFile();
    void saveAsFile();
    void undo();
    void redo();
    void cut();
    void copy();
    void paste();
    void updateStyles();
    void syncUIToObject(GraphicsObject* obj);

private:
    // Implemented in vector_editor_setup.cpp
    void createActions();
    void createMenus();
    
    // Implemented in vector_editor_toolbar.cpp
    void createToolbar();

    // Member Variables
    Canvas canvas_;
    ObjectStack stack_;
    Display* display_;
    QScrollArea* scrollArea_;
    std::string currentFilePath_;
    std::unique_ptr<GraphicsObject> clipboard_;

    // Tools
    RectangleTool rectTool_;
    CircleTool    circleTool_;
    LineTool      lineTool_;
    HexagonTool   hexTool_;
    FreeHandTool  sketchTool_;
    SelectionTool selectTool_;
    TextTool      textTool_;

    // UI Elements
    QSpinBox* widthSpinner_;
    QSpinBox* rxSpinner_;
    QSpinBox* rySpinner_;
    QComboBox* strokeCombo_;
    QComboBox* fillCombo_;
    
    // Actions
    QAction* newAction_;
    QAction* openAction_;
    QAction* saveAction_;
    QAction* saveAsAction_;
    QAction* closeAction_;
    
    QAction* undoAction_;
    QAction* redoAction_;
    QAction* cutAction_;
    QAction* copyAction_;
    QAction* pasteAction_;
};
