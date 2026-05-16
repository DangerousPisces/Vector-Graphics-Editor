#include <QApplication>
#include "UI/vector_editor.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    VectorEditor editor;
    editor.show();

    return app.exec();
}