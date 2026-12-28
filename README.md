# User Interfaces and Graphics Libraries - AGH

This repository contains laboratory assignments for the "User Interfaces and Graphics Libraries" (*Interfejsy użytkownika i biblioteki graficzne*) course at AGH University of Science and Technology. All projects are written in C++ using SFML, Dear ImGui, wxWidgets, FreeImage and CImg.

## Technologies Used
- **C++17** (or newer)
- **SFML 2.5+ / 3.x** (Simple and Fast Multimedia Library)
- **Dear ImGui** (immediate-mode UI rendering)
- **wxWidgets 3.x** (cross-platform GUI library, UI layouts made in wxFormBuilder)
- **FreeImage** (image loading and EXIF metadata)
- **CImg** (image processing)

## Repository Structure

| Folder | Topic | Libraries |
|--------|-------|-----------|
| `lab01` | Sokoban clone | SFML |
| `lab02` | Simple Paint | SFML + ImGui |
| `lab03` | Color models and spaces | SFML |
| `lab04` | Vector graphics & GUI components | wxWidgets |
| `lab05` | 2D function plot with transformations | wxWidgets |
| `lab06` | 3D wireframe rendering | wxWidgets |
| `lab07` | Raster image processing | wxWidgets |
| `lab08` | 3D surface from scattered data | wxWidgets |
| `lab09` | EXIF metadata & image effects | wxWidgets + FreeImage + CImg |

---

## 🎮 Lab 01: Sokoban Clone (SFML Basics)
A simple clone of the classic 1982 Japanese logic game, Sokoban.
- **Goal:** The player must push crates onto designated target locations.
- **Mechanics:** Crates can only be pushed one at a time using the arrow keys. The game handles window resizing correctly and can be exited with the `ESC` key.

## 🖌️ Lab 02: Simple Paint (SFML + ImGui)
An interactive drawing application for creating basic geometric shapes.
- **Window:** Fixed 1800x900 resolution.
- **Menu Bar:** New file, Open PNG, Save As PNG (saves only the canvas, without UI elements) and Exit.
- **Tools Panel:** Implemented with ImGui. Lets the user pick a drawing tool (Line, Rectangle, Filled Rectangle, Circle).
- **Tool Options:** Border color and fill color pickers, plus border thickness and line style options.
- `imgui-sfml-examples/` contains the reference ImGui + SFML examples provided for the course.

## 🌈 Lab 03: Color Models and Spaces
An application that renders four color wheels, each representing a different color model: **HSL, HSV, CMY and RGB**.
- **Mechanics:** Pixel position maps to hue/saturation (or the equivalent parameters) in polar coordinates.
- **Interactivity:** A slider adjusts the third component of every model at once (L for HSL, V for HSV, Y for CMY, B for RGB).
- **Optimization:** The raw `sf::Image` buffer is updated only when the slider value changes, keeping redraw times low.

## 🐵 Lab 04: Vector Graphics & GUI Components (wxWidgets)
A vector drawing application featuring an interactive monkey with customizable accessories.
- **Double Buffering:** `wxBufferedDC` and `wxClientDC` inside a custom `wxPanel` eliminate flickering during redraws and resizing.
- **Coordinate Transformation:** `wxDC::SetDeviceOrigin` keeps the monkey's arm-torso joint centered regardless of window size.
- **Interactive Controls:**
  - **`wxCheckBox`:** Toggles a banana loaded from a PNG via `wxImage` and switches the monkey's expression from sad to happy.
  - **`wxScrollBar` & `wxGauge`:** Control and display the tilt angle of the arm holding the banana.
  - **`wxColourDialog`:** Native color picker for the star's color.
  - **`wxChoice`:** Switches the shape drawn above the monkey (star via `DrawPolygon`, crescent moon or sun).
  - **`wxTextCtrl`:** Renders horizontal and 90°-rotated text (`DrawRotatedText`) in real time.
- **Image Export:** A `wxButton` opens a `wxFileDialog` and saves the canvas to a PNG file.

## 📈 Lab 05: 2D Function Plot with Transformations (wxWidgets)
A function plotter built on 2D homogeneous transformation matrices (`vecmat`).
- **Functions:** Choose between `x + sin(4x)`, `x²` and `0.5·exp(4x − 3x²)`.
- **World Coordinates:** Editable world window (x0, y0, x1, y1) and plotting range (x start/stop); the Y min/max of the function are shown live.
- **Transformations:** Rotation by a scrollbar angle around either the screen center or the coordinate system origin, plus translation (dX, dY).
- **Config Files:** Load and save the whole configuration to `.cfg` files.

## 🧊 Lab 06: 3D Wireframe Rendering (wxWidgets)
A wireframe viewer for 3D models loaded from `.geo` files (e.g. `szescian.geo` – cube, `samolot.geo` – airplane).
- **Transformations:** Translation, rotation and scaling along X, Y and Z, each controlled by a scrollbar, composed as 4x4 matrices.
- **Projection:** Perspective projection with the camera placed at a fixed distance.
- **Clipping:** Segments crossing the projection plane are clipped so geometry behind the camera is not drawn.

## 🖼️ Lab 07: Raster Image Processing (wxWidgets)
An image editor that applies operations to a loaded picture with `wxImage`.
- **Built-in operations:** Grayscale, blur, mirror, color replacement, rescaling to 320x240, rotation by 30°, hue shift by 180° and masking with `mask.png`.
- **Hand-written filters:** Brightness and contrast sliders (−100 to 100), vertical Prewitt edge detection and per-channel threshold at 128.

## 🏔️ Lab 08: 3D Surface from Scattered Data (wxWidgets)
Visualizes a surface reconstructed from scattered sample points.
- **Interpolation:** Shepard's method (inverse distance weighting) on a 250x250 grid, with four sample datasets.
- **Rendering:** A pseudo-3D view drawn column by column with a floating-horizon algorithm.
- **Controls:** Sliders for rotation and tilt, and a checkbox to switch between grayscale and a blue–green–red color map.

## 📷 Lab 09: EXIF Metadata & Image Effects (wxWidgets + FreeImage + CImg)
An image viewer that combines several libraries.
- **Loading:** JPG files are loaded with FreeImage, and their EXIF metadata (main, EXIF, GPS, maker note, interop) is listed in a text box.
- **Censor:** Blurs a selected region of the image with CImg.
- **Erode:** Applies morphological erosion.
- **Animation:** A timer-driven effect where two Gaussian "spotlights" circle around the image.

---

*This README was generated with AI assistance.*
