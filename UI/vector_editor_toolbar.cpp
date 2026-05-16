#include "vector_editor.hpp"
#include <QHBoxLayout>
#include <QVBoxLayout> 

void VectorEditor::createToolbar() {
    QWidget* toolBar = new QWidget();
    toolBar->setAutoFillBackground(true);
    toolBar->setPalette(QPalette(Qt::lightGray));

    QHBoxLayout* toolLayout = new QHBoxLayout(toolBar);
    toolLayout->setAlignment(Qt::AlignLeft);
    toolLayout->setContentsMargins(5, 5, 5, 5);

    // --- Buttons ---
    QPushButton* btnUndo = new QPushButton();
    btnUndo->setIcon(undoAction_->icon());
    connect(btnUndo, &QPushButton::clicked, undoAction_, &QAction::trigger);

    QPushButton* btnRedo = new QPushButton();
    btnRedo->setIcon(redoAction_->icon());
    connect(btnRedo, &QPushButton::clicked, redoAction_, &QAction::trigger);

    // This helper clears the selection first, then sets the new tool.
    auto switchTool = [this](Tool* t) {
        selectTool_.clearSelection(); 
        display_->setTool(t);
        display_->update();           // Redraw so the selection box disappears
    };
    
    QPushButton* btnSelect = new QPushButton("Select");
    QPushButton* btnRect   = new QPushButton("Rectangle");
    QPushButton* btnCircle = new QPushButton("Circle");
    QPushButton* btnHex    = new QPushButton("Hexagon");
    QPushButton* btnLine   = new QPushButton("Line");
    QPushButton* btnSketch = new QPushButton("Sketch");
    QPushButton* btnText   = new QPushButton("Text");

    // 2. USE the Helper Lambda (Notice the [=] to capture switchTool)
    connect(btnSelect, &QPushButton::clicked, [=]() { switchTool(&selectTool_); });
    connect(btnRect,   &QPushButton::clicked, [=]() { switchTool(&rectTool_); });
    connect(btnCircle, &QPushButton::clicked, [=]() { switchTool(&circleTool_); });
    connect(btnHex,    &QPushButton::clicked, [=]() { switchTool(&hexTool_); });
    connect(btnLine,   &QPushButton::clicked, [=]() { switchTool(&lineTool_); });
    connect(btnSketch, &QPushButton::clicked, [=]() { switchTool(&sketchTool_); });
    connect(btnText,   &QPushButton::clicked, [=]() { switchTool(&textTool_); });

    widthSpinner_ = new QSpinBox();
    widthSpinner_->setRange(1, 500);
    widthSpinner_->setValue(1);
    connect(widthSpinner_, &QSpinBox::valueChanged, this, &VectorEditor::updateStyles);

    strokeCombo_ = new QComboBox();
    strokeCombo_->addItems({"black", "red", "green", "blue", "yellow", "none"});
    connect(strokeCombo_, &QComboBox::currentTextChanged, this, &VectorEditor::updateStyles);

    fillCombo_ = new QComboBox();
    fillCombo_->addItems({"none", "black", "red", "green", "blue", "yellow"});
    connect(fillCombo_, &QComboBox::currentTextChanged, this, &VectorEditor::updateStyles);

    rxSpinner_ = new QSpinBox();
    rxSpinner_->setRange(0, 2000);
    rxSpinner_->setValue(0);
    connect(rxSpinner_, &QSpinBox::valueChanged, this, &VectorEditor::updateStyles);

    rySpinner_ = new QSpinBox();
    rySpinner_->setRange(0, 2000);
    rySpinner_->setValue(0);
    connect(rySpinner_, &QSpinBox::valueChanged, this, &VectorEditor::updateStyles);

    // --- Add to Toolbar Layout ---
    toolLayout->addWidget(btnUndo); toolLayout->addWidget(btnRedo);
    toolLayout->addSpacing(15);
    toolLayout->addWidget(btnSelect); toolLayout->addWidget(btnRect);
    toolLayout->addWidget(btnCircle); toolLayout->addWidget(btnHex);
    toolLayout->addWidget(btnLine); toolLayout->addWidget(btnSketch);
    toolLayout->addWidget(btnText);
    toolLayout->addSpacing(20);
    toolLayout->addWidget(new QLabel("Width:")); toolLayout->addWidget(widthSpinner_);
    toolLayout->addWidget(new QLabel("Stroke:")); toolLayout->addWidget(strokeCombo_);
    toolLayout->addWidget(new QLabel("Fill:")); toolLayout->addWidget(fillCombo_);

    toolLayout->addSpacing(10); 
    toolLayout->addWidget(new QLabel("Rx:")); toolLayout->addWidget(rxSpinner_);
    toolLayout->addWidget(new QLabel("Ry:")); toolLayout->addWidget(rySpinner_);

    QVBoxLayout* mainLayout = qobject_cast<QVBoxLayout*>(centralWidget()->layout());
    
    if (mainLayout) {
        mainLayout->addWidget(toolBar, 0);
        mainLayout->addWidget(scrollArea_, 1);
    }
    
    // Set defaults
    display_->setTool(&rectTool_);
    updateStyles();
}