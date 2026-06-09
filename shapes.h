#ifndef SHAPES_H
#define SHAPES_H

#define WIDTH 50
#define HEIGHT 20
#define MAX_SHAPES 100

typedef enum {
    SHAPE_LINE,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;

typedef struct {
    int x1, y1;
    int x2, y2;
} LineParams;

typedef struct {
    int x, y;
    int width, height;
} RectParams;

typedef struct {
    int xc, yc;
    int r;
} CircleParams;

typedef struct {
    int x1, y1;
    int x2, y2;
    int x3, y3;
} TriangleParams;

typedef struct {
    ShapeType type;
    union {
        LineParams line;
        RectParams rect;
        CircleParams circle;
        TriangleParams triangle;
    } params;
} Shape;

// Function prototypes
void init_canvas(char canvas[HEIGHT][WIDTH]);
void draw_line(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2);
void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int w, int h);
void draw_circle(char canvas[HEIGHT][WIDTH], int xc, int yc, int r);
void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3);
void display_canvas(char canvas[HEIGHT][WIDTH]);

#endif // SHAPES_H
