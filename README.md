# 2D Graphics Editor in C

A menu-driven command-line 2D Graphics Editor written in C. Draw shapes (lines, rectangles, circles, and triangles) on a $20 \times 50$ 2D character array canvas. 

## Features
- **Canvas Display**: Renders the canvas inside borders with column and row numbers for precise placement.
- **Draw Shapes**:
  - **Line**: Using Bresenham's line algorithm.
  - **Rectangle**: Outlines of a rectangle using defined width and height.
  - **Circle**: Using the Midpoint Circle algorithm.
  - **Triangle**: Formed by connecting three lines between three coordinates.
- **Interactive Operations**:
  - **Add Shape**: Enter parameters for new shapes.
  - **Delete Shape**: Select a shape from the list and delete it.
  - **Modify Shape**: Select a shape from the list and edit its parameters.
  - **List Shapes**: Review all shapes on the canvas.
  - **Clear Canvas**: Reset the canvas by deleting all active shapes.
- **Safety**: Safe integer parsing prevents infinite loops on bad input, and coordinate clipping prevents program crashes on out-of-bounds inputs.

## File Structure
- `shapes.h`: Coordinate constants and shape structures.
- `shapes.c`: Implementations of line, circle, rectangle, and triangle drawing algorithms.
- `main.c`: Menu execution loop, shapes list administration, and console utilities.

## Compilation and Execution

### Using GCC (MinGW)
To compile the project:
```bash
gcc -Wall -Wextra -std=c99 main.c shapes.c -o graphics_editor.exe
```

To run the application:
```bash
./graphics_editor.exe
```
