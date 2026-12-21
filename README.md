# 3D Point Plotting System

A native C++ application for interactive 3D point visualization, built using **wxWidgets, OpenGL, and modern C++**.

The project focuses on rendering 3D coordinate points in an interactive viewport, with camera manipulation and a modular architecture designed to support future point-cloud processing and visualization features.

## Overview

The 3D Point Plotting System provides a graphical environment to visualize points in three-dimensional space using their X, Y, and Z coordinates.

It uses OpenGL for graphics rendering and wxWidgets for the desktop GUI. The rendering viewport supports interactive camera operations, allowing users to inspect point distributions from different viewing directions.

The project is being developed with an emphasis on graphics programming, coordinate transformations, camera mathematics, and efficient C++ application design.

## Features

### 3D Visualization
- Render 3D points using OpenGL.
- Represent points using XYZ spatial coordinates.
- Support individual point properties, including RGB color information.
- Interactive 3D visualization within a desktop viewport.

### Interactive Camera Controls
- **Rotation:** Rotate the camera to inspect the point distribution from different directions.
- **Panning:** Move the viewing position across the 3D scene.
- **Zooming:** Adjust the viewing scale interactively.
- Camera transformations for navigating the 3D environment.

### Graphics and Viewport
- OpenGL-based rendering pipeline.
- 3D coordinate system and axis visualization.
- Orthographic viewing and camera projection development.
- Dynamic viewport rendering.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++20 | Core application development |
| wxWidgets | Desktop GUI and window management |
| OpenGL | 3D graphics rendering |
| GLAD | OpenGL function loading |
| GLFW | OpenGL-related windowing support |
| Visual Studio | Development environment |

## Project Architecture

The solution is organized into separate modules to maintain code separation and improve maintainability.

```text
3D-Point-Plotting-System/
│
├── PointPlottingSystem/
│   └── Main application and GUI
│
├── Structs/
│   └── Point structures and data definitions
│
├── Algorithms/
│   └── Geometry and algorithm implementations
│
├── Linking/
│   └── External libraries and dependencies
│
└── README.md
```

### Modules

**1. PointPlottingSystem**

The main application module. Responsible for GUI initialization, viewport management, user interaction, and OpenGL rendering.

**2. Structs**

Contains the data structures used throughout the application, including 3D point representations and their associated properties.

**3. Algorithms**

A separate module for implementing computational algorithms and point-processing operations.

## Development Environment

- IDE: Microsoft Visual Studio
- Language Standard: C++20
- Platform: Windows
- Architecture: x64
- Configuration: Debug / Release

## Building the Project

1. Clone the repository:

```bash
git clone https://github.com/rameshkannan1611/3D-Point-Plotting-System.git
```

2. Open the Visual Studio solution (`.sln`).

3. Select the `x64` platform and either `Debug` or `Release` configuration.

4. Ensure the required external libraries are available and their include/library paths are configured.

5. Build the solution and run the main application.

## Future Improvements

- Point-cloud file import and export.
- Efficient rendering of large point datasets.
- Advanced point-selection and interaction tools.
- Additional camera projection modes.
- Spatial data structures for point queries.
- Point-cloud processing and geometric operations.

## Author

**Ramesh S**

C++ Developer | CAE Software Development | Computational Geometry

[GitHub](https://github.com/rameshkannan1611)

---

*This project is an ongoing exploration of C++, computer graphics, 3D mathematics, and efficient visualization techniques.*

<img width="800" height="420" alt="Glimpse_Of_App" src="https://github.com/user-attachments/assets/c6da9c89-e457-4cf7-93b1-0211537b014a" />
