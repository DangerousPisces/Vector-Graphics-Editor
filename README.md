# Vector Editor (MyDrawingApp)

A C++ vector graphics editor built with the **Qt6 framework**. This application allows users to create, manipulate, and style vector shapes, as well as save/load work using the standard **SVG format**.

## 🚀 Features

* **Drawing Tools**:
    * **Basic Shapes**: Rectangle, Circle, Hexagon, Line.
    * **Freehand**: Sketch tool for drawing arbitrary paths.
    * **Text**: Add text elements to the canvas.
* **Editing Capabilities**:
    * **Selection**: Move and Resize objects with visual handles.
    * **Clipboard**: Cut, Copy, and Paste shapes.
    * **History**: Robust Undo/Redo system for geometry and style changes.
* **Styling**:
    * Customizable **Stroke Color**, **Fill Color**, and **Stroke Width**.
* **File I/O**:
    * **SVG Support**: Open and Save projects as standard `.svg` files.

## 🛠️ Requirements

* **C++ Compiler**: Must support **C++17** or later.
* **CMake**: Version **3.16** or higher.
* **Qt6**: Specifically the `Qt6::Widgets` module.

## 📦 Installation & Build

You can build the project using the provided helper script or manually via CMake.

### Option 1: Using the Build Script (Linux/macOS)
The project includes a `build.sh` script that automatically cleans the directory, runs CMake, and compiles the project.

1.  Make the script executable:
    ```bash
    chmod +x build.sh
    ```
2.  Run the script:
    ```bash
    ./build.sh
    ```
3.  Run the application:
    ```bash
    ./build/MyDrawingApp
    ```

### Option 2: Manual Build (Windows/Linux/macOS)
If you prefer building manually or are on Windows:

```bash
mkdir build
cd build
cmake ..
make    # On Windows with MSVC, use "cmake --build ."