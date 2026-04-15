# PCB Tracing - Component Matcher

A C++ application for detecting and matching PCB components based on visual characteristics using Qt6 and OpenCV.

## Features

- **PCB Image Loading**: Load PCB images in various formats (PNG, JPG, BMP, TIFF)
- **Component Detection**: Automatically detect components on PCB using OpenCV
- **Visual Feature Extraction**: Extract color, shape, size, and other visual parameters
- **Reference Marking**: Mark a reference component by clicking on it
- **Automatic Matching**: Automatically mark all components matching the reference
- **Delphi 7 Style UI**: Classic Borland Delphi 7-style interface with menu bar, toolbar, and dockable panels
- **Adjustable Tolerances**: Fine-tune color, size, and shape matching tolerances
- **Export Results**: Save marked images with component annotations

## Architecture

### Clean Code Structure

Each file has a single responsibility:

#### Models (`include/models/`, `src/models/`)
- `component.h/cpp` - Component entity with status and parameters
- `componentparameters.h/cpp` - Visual feature structure and matching logic

#### OpenCV Processing (`include/opencv/`, `src/opencv/`)
- `imageprocessor.h/cpp` - Image loading, conversion, and basic processing
- `featureextractor.h/cpp` - Extract visual features from components
- `componentdetector.h/cpp` - Detect and manage components

#### UI Components (`include/ui/`, `src/ui/`)
- `mainwindow.h/cpp` - Main application window with Delphi 7 style
- `pcbimageview.h/cpp` - Custom widget for displaying PCB images
- `componentinfopanel.h/cpp` - Panel showing component details

#### Core (`include/core/`, `src/core/`)
- `application.h/cpp` - Application-level logic (placeholder for future expansion)

## Building

### Prerequisites

- CMake 3.16 or higher
- C++17 compatible compiler
- Qt6 (Widgets, Core, Gui modules)
- OpenCV 4.x

### Build Instructions

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
cmake --build .

# Run
./bin/PCBTracing
```

### Platform-specific Notes

#### Linux
```bash
sudo apt-get install qt6-base-dev libopencv-dev
```

#### Windows
Install Qt6 and OpenCV via official installers or vcpkg:
```bash
vcpkg install qt6-base opencv
```

#### macOS
```bash
brew install qt6 opencv
```

## Usage

1. **Load Image**: Click File > Open Image or press Ctrl+O
2. **Detect Components**: Click Processing > Detect Components or press Ctrl+D
3. **Mark Reference**: Click on a component to mark it as reference
4. **View Matches**: Matching components are automatically highlighted
5. **Adjust Tolerances**: Use the Settings panel to fine-tune matching
6. **Save Results**: Click File > Save Image to export marked image

## UI Layout (Delphi 7 Style)

```
+----------------------------------------------------------+
| Menu Bar: File | Processing | Help                       |
+----------------------------------------------------------+
| Toolbar: [Open] [Save] | [Detect] [Clear]                |
+----------------------------------------------------------+
|          |                                    | Settings |
| Info     |                                    +----------+
| Panel    |         PCB Image View             | Color    |
|          |                                    | Size     |
| Shape    |                                    | Shape    |
| Size     |                                    |          |
| Color    |                                    |          |
|          |                                    |          |
+----------+------------------------------------+----------+
| Status Bar: Ready | Components: 0 | Matched: 0           |
+----------------------------------------------------------+
```

## Component Matching Algorithm

The matching algorithm compares components based on:

1. **Color** (40% weight): RGB color distance
2. **Shape** (35% weight): 
   - Shape type (rectangle, circle, ellipse, polygon)
   - Aspect ratio
   - Circularity
   - Solidity
3. **Size** (25% weight):
   - Bounding box dimensions
   - Area

Users can adjust tolerances for each parameter category.

## License

See LICENSE file for details.

## Contributing

This is a clean code implementation where each file has a specific function.
When adding new features, maintain the separation of concerns principle.
