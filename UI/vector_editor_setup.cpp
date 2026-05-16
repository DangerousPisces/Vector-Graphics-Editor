#include "vector_editor.hpp"
#include <QVBoxLayout>
#include <QStyle>
#include <QScrollArea>
#include <QMenuBar>

VectorEditor::VectorEditor(QWidget *parent)
    : QMainWindow(parent), stack_(&canvas_), clipboard_(nullptr),
      rectTool_(&canvas_, &stack_), circleTool_(&canvas_, &stack_),
      lineTool_(&canvas_, &stack_), hexTool_(&canvas_, &stack_),
      sketchTool_(&canvas_, &stack_), selectTool_(&canvas_, &stack_),
      textTool_(&canvas_, &stack_)
{
    setWindowTitle("Vector Editor");
    resize(1200, 1000);
    
    display_ = new Display(&canvas_, &stack_); // Main drawing widget

    connect(display_, &Display::objectSelected, this, &VectorEditor::syncUIToObject);

    scrollArea_ = new QScrollArea(); 
    scrollArea_->setWidget(display_); // Wraps display in a scrollable container
    scrollArea_->setAlignment(Qt::AlignCenter);
    scrollArea_->setBackgroundRole(QPalette::Dark); // Provides contrast against the white canvas

    createActions(); // Initializes logic for buttons and shortcuts
    createMenus(); // populates the top menu bar
    
    QWidget* centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    centralWidget->setLayout(mainLayout);

    createToolbar(); // Calls function in vector_editor_toolbar.cpp
}

VectorEditor::~VectorEditor() {}

void VectorEditor::createActions() {
    // File Management Actions
    newAction_ = new QAction("New", this);
    connect(newAction_, &QAction::triggered, this, &VectorEditor::newFile);

    openAction_ = new QAction("Open", this);
    connect(openAction_, &QAction::triggered, this, &VectorEditor::openFile);

    saveAction_ = new QAction("Save", this);
    connect(saveAction_, &QAction::triggered, this, &VectorEditor::saveFile);

    saveAsAction_ = new QAction("Save As", this);
    connect(saveAsAction_, &QAction::triggered, this, &VectorEditor::saveAsFile);

    closeAction_ = new QAction("Close", this);
    connect(closeAction_, &QAction::triggered, this, &QWidget::close);

    // Edit & History Actions
    undoAction_ = new QAction("Undo", this);
    undoAction_->setIcon(style()->standardIcon(QStyle::SP_ArrowBack));
    connect(undoAction_, &QAction::triggered, this, &VectorEditor::undo);

    redoAction_ = new QAction("Redo", this);
    redoAction_->setIcon(style()->standardIcon(QStyle::SP_ArrowForward));
    connect(redoAction_, &QAction::triggered, this, &VectorEditor::redo);

    // Clipboard Actions
    cutAction_ = new QAction("Cut", this);
    connect(cutAction_, &QAction::triggered, this, &VectorEditor::cut);

    copyAction_ = new QAction("Copy", this);
    connect(copyAction_, &QAction::triggered, this, &VectorEditor::copy);

    pasteAction_ = new QAction("Paste", this);
    connect(pasteAction_, &QAction::triggered, this, &VectorEditor::paste);
}

void VectorEditor::createMenus() {
    QMenuBar* menuBar = this->menuBar();
    menuBar->setNativeMenuBar(false);

    QMenu* fileMenu = menuBar->addMenu("File");
    fileMenu->addAction(newAction_);
    fileMenu->addAction(openAction_);
    fileMenu->addAction(saveAction_);
    fileMenu->addAction(saveAsAction_);
    fileMenu->addSeparator();
    fileMenu->addAction(closeAction_);

    QMenu* editMenu = menuBar->addMenu("Edit");
    editMenu->addAction(undoAction_);
    editMenu->addAction(redoAction_);
    editMenu->addSeparator();
    editMenu->addAction(cutAction_);
    editMenu->addAction(copyAction_);
    editMenu->addAction(pasteAction_);
}