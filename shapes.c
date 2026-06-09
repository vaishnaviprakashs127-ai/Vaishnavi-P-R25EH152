#include "shapes.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void init_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            canvas[r][c] = '_';
        }
    }
}

void draw_line(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        if (x1 >= 0 && x1 < WIDTH && y1 >= 0 && y1 < HEIGHT) {
            canvas[y1][x1] = '*';
        }
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    
    // Draw horizontal lines (top and bottom)
    for (int i = 0; i < w; i++) {
        int px = x + i;
        if (px >= 0 && px < WIDTH) {
            if (y >= 0 && y < HEIGHT) canvas[y][px] = '*';
            if (y + h - 1 >= 0 && y + h - 1 < HEIGHT) canvas[y + h - 1][px] = '*';
        }
    }
    
    // Draw vertical lines (left and right)
    for (int i = 0; i < h; i++) {
        int py = y + i;
        if (py >= 0 && py < HEIGHT) {
            if (x >= 0 && x < WIDTH) canvas[py][x] = '*';
            if (x + w - 1 >= 0 && x + w - 1 < WIDTH) canvas[py][x + w - 1] = '*';
        }
    }
}

void draw_circle(char canvas[HEIGHT][WIDTH], int xc, int yc, int r) {
    if (r < 0) return;
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    // Helper macro to plot points safely
    #define PLOT(px, py) do { \
        if ((px) >= 0 && (px) < WIDTH && (py) >= 0 && (py) < HEIGHT) { \
            canvas[py][px] = '*'; \
        } \
    } while(0)

    PLOT(xc + x, yc + y);
    PLOT(xc - x, yc + y);
    PLOT(xc + x, yc - y);
    PLOT(xc - x, yc - y);
    PLOT(xc + y, yc + x);
    PLOT(xc - y, yc + x);
    PLOT(xc + y, yc - x);
    PLOT(xc - y, yc - x);

    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        PLOT(xc + x, yc + y);
        PLOT(xc - x, yc + y);
        PLOT(xc + x, yc - y);
        PLOT(xc - x, yc - y);
        PLOT(xc + y, yc + x);
        PLOT(xc - y, yc + x);
        PLOT(xc + y, yc - x);
        PLOT(xc - y, yc - x);
    }
    #undef PLOT
}

void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(canvas, x1, y1, x2, y2);
    draw_line(canvas, x2, y2, x3, y3);
    draw_line(canvas, x3, y3, x1, y1);
}

void display_canvas(char canvas[HEIGHT][WIDTH]) {
    // Print column headers
    // Tens digit
    printf("   ");
    for (int c = 0; c < WIDTH; c++) {
        if (c % 10 == 0) {
            printf("%d", c / 10);
        } else {
            printf(" ");
        }
    }
    printf("\n");

    // Units digit
    printf("   ");
    for (int c = 0; c < WIDTH; c++) {
        printf("%d", c % 10);
    }
    printf("\n");

    // Border line top
    printf("  +");
    for (int c = 0; c < WIDTH; c++) {
        printf("-");
    }
    printf("+\n");

    // Print canvas rows with vertical borders and row numbers
    for (int r = 0; r < HEIGHT; r++) {
        printf("%2d|", r);
        for (int c = 0; c < WIDTH; c++) {
            putchar(canvas[r][c]);
        }
        printf("|\n");
    }

    // Border line bottom
    printf("  +");
    for (int c = 0; c < WIDTH; c++) {
        printf("-");
    }
    printf("+\n\n");
}
