#include <stdio.h>
#include <stdlib.h>
#include "shapes.h"

// Clear standard input buffer to prevent infinite loops and handle bad inputs
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Prompt and safely parse integer input in a specified range [min_val, max_val]
int get_int(const char *prompt, int min_val, int max_val) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            if (value >= min_val && value <= max_val) {
                clear_input_buffer();
                return value;
            } else {
                printf("\033[1;31mError: Value must be between %d and %d.\033[0m\n", min_val, max_val);
            }
        } else {
            printf("\033[1;31mError: Invalid integer input. Please try again.\033[0m\n");
        }
        clear_input_buffer();
    }
}

// Print info about a shape
void print_shape_info(int idx, Shape s) {
    switch (s.type) {
        case SHAPE_LINE:
            printf("%d. [Line] from (%d, %d) to (%d, %d)\n", idx, s.params.line.x1, s.params.line.y1, s.params.line.x2, s.params.line.y2);
            break;
        case SHAPE_RECTANGLE:
            printf("%d. [Rectangle] Top-Left at (%d, %d), width %d, height %d\n", idx, s.params.rect.x, s.params.rect.y, s.params.rect.width, s.params.rect.height);
            break;
        case SHAPE_CIRCLE:
            printf("%d. [Circle] Center at (%d, %d), radius %d\n", idx, s.params.circle.xc, s.params.circle.yc, s.params.circle.r);
            break;
        case SHAPE_TRIANGLE:
            printf("%d. [Triangle] Vertices (%d, %d), (%d, %d), (%d, %d)\n", idx, s.params.triangle.x1, s.params.triangle.y1, s.params.triangle.x2, s.params.triangle.y2, s.params.triangle.x3, s.params.triangle.y3);
            break;
    }
}

// Render the entire scene (order of drawing determines layering)
void render_scene(Shape list[], int count, char canvas[HEIGHT][WIDTH]) {
    init_canvas(canvas);
    for (int i = 0; i < count; i++) {
        Shape s = list[i];
        switch (s.type) {
            case SHAPE_LINE:
                draw_line(canvas, s.params.line.x1, s.params.line.y1, s.params.line.x2, s.params.line.y2);
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(canvas, s.params.rect.x, s.params.rect.y, s.params.rect.width, s.params.rect.height);
                break;
            case SHAPE_CIRCLE:
                draw_circle(canvas, s.params.circle.xc, s.params.circle.yc, s.params.circle.r);
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(canvas, s.params.triangle.x1, s.params.triangle.y1, s.params.triangle.x2, s.params.triangle.y2, s.params.triangle.x3, s.params.triangle.y3);
                break;
        }
    }
}

// Add a shape to the list
void add_shape_flow(Shape list[], int *count) {
    if (*count >= MAX_SHAPES) {
        printf("\033[1;31mError: Maximum shape limit reached (%d shapes).\033[0m\n", MAX_SHAPES);
        return;
    }

    printf("\n\033[1;36m--- Add a New Shape ---\033[0m\n");
    printf("1. Line\n");
    printf("2. Rectangle\n");
    printf("3. Circle\n");
    printf("4. Triangle\n");
    printf("5. Cancel\n");
    
    int choice = get_int("Select Shape Type (1-5): ", 1, 5);
    if (choice == 5) {
        printf("Add shape cancelled.\n");
        return;
    }

    Shape new_shape;
    switch (choice) {
        case 1:
            new_shape.type = SHAPE_LINE;
            printf("Enter start point:\n");
            new_shape.params.line.x1 = get_int("  X1 (0 to 49): ", 0, WIDTH - 1);
            new_shape.params.line.y1 = get_int("  Y1 (0 to 19): ", 0, HEIGHT - 1);
            printf("Enter end point:\n");
            new_shape.params.line.x2 = get_int("  X2 (0 to 49): ", 0, WIDTH - 1);
            new_shape.params.line.y2 = get_int("  Y2 (0 to 19): ", 0, HEIGHT - 1);
            break;
        case 2:
            new_shape.type = SHAPE_RECTANGLE;
            printf("Enter top-left corner:\n");
            new_shape.params.rect.x = get_int("  X (0 to 49): ", 0, WIDTH - 1);
            new_shape.params.rect.y = get_int("  Y (0 to 19): ", 0, HEIGHT - 1);
            printf("Enter dimensions:\n");
            new_shape.params.rect.width = get_int("  Width (1 to 50): ", 1, WIDTH);
            new_shape.params.rect.height = get_int("  Height (1 to 20): ", 1, HEIGHT);
            break;
        case 3:
            new_shape.type = SHAPE_CIRCLE;
            printf("Enter center point:\n");
            new_shape.params.circle.xc = get_int("  Center X (0 to 49): ", 0, WIDTH - 1);
            new_shape.params.circle.yc = get_int("  Center Y (0 to 19): ", 0, HEIGHT - 1);
            new_shape.params.circle.r = get_int("  Radius (0 to 50): ", 0, WIDTH);
            break;
        case 4:
            new_shape.type = SHAPE_TRIANGLE;
            printf("Enter Vertex 1:\n");
            new_shape.params.triangle.x1 = get_int("  X1 (0 to 49): ", 0, WIDTH - 1);
            new_shape.params.triangle.y1 = get_int("  Y1 (0 to 19): ", 0, HEIGHT - 1);
            printf("Enter Vertex 2:\n");
            new_shape.params.triangle.x2 = get_int("  X2 (0 to 49): ", 0, WIDTH - 1);
            new_shape.params.triangle.y2 = get_int("  Y2 (0 to 19): ", 0, HEIGHT - 1);
            printf("Enter Vertex 3:\n");
            new_shape.params.triangle.x3 = get_int("  X3 (0 to 49): ", 0, WIDTH - 1);
            new_shape.params.triangle.y3 = get_int("  Y3 (0 to 19): ", 0, HEIGHT - 1);
            break;
    }

    list[*count] = new_shape;
    (*count)++;
    printf("\033[1;32mShape added successfully!\033[0m\n");
}

// Delete a shape from the list
void delete_shape_flow(Shape list[], int *count) {
    if (*count == 0) {
        printf("\033[1;33mThe canvas has no shapes to delete.\033[0m\n");
        return;
    }

    printf("\n\033[1;36m--- Active Shapes ---\033[0m\n");
    for (int i = 0; i < *count; i++) {
        print_shape_info(i + 1, list[i]);
    }
    printf("%d. Cancel\n", *count + 1);

    int choice = get_int("Select the shape number to delete: ", 1, *count + 1);
    if (choice == *count + 1) {
        printf("Delete cancelled.\n");
        return;
    }

    int del_idx = choice - 1;
    for (int i = del_idx; i < *count - 1; i++) {
        list[i] = list[i + 1];
    }
    (*count)--;
    printf("\033[1;32mShape deleted successfully!\033[0m\n");
}

// Modify a shape in the list
void modify_shape_flow(Shape list[], int count) {
    if (count == 0) {
        printf("\033[1;33mThe canvas has no shapes to modify.\033[0m\n");
        return;
    }

    printf("\n\033[1;36m--- Active Shapes ---\033[0m\n");
    for (int i = 0; i < count; i++) {
        print_shape_info(i + 1, list[i]);
    }
    printf("%d. Cancel\n", count + 1);

    int choice = get_int("Select the shape number to modify: ", 1, count + 1);
    if (choice == count + 1) {
        printf("Modification cancelled.\n");
        return;
    }

    int mod_idx = choice - 1;
    Shape *s = &list[mod_idx];

    printf("\nModifying: ");
    print_shape_info(choice, *s);

    switch (s->type) {
        case SHAPE_LINE:
            printf("Enter new parameters:\n");
            s->params.line.x1 = get_int("  New X1 (0 to 49): ", 0, WIDTH - 1);
            s->params.line.y1 = get_int("  New Y1 (0 to 19): ", 0, HEIGHT - 1);
            s->params.line.x2 = get_int("  New X2 (0 to 49): ", 0, WIDTH - 1);
            s->params.line.y2 = get_int("  New Y2 (0 to 19): ", 0, HEIGHT - 1);
            break;
        case SHAPE_RECTANGLE:
            printf("Enter new parameters:\n");
            s->params.rect.x = get_int("  New X (0 to 49): ", 0, WIDTH - 1);
            s->params.rect.y = get_int("  New Y (0 to 19): ", 0, HEIGHT - 1);
            s->params.rect.width = get_int("  New Width (1 to 50): ", 1, WIDTH);
            s->params.rect.height = get_int("  New Height (1 to 20): ", 1, HEIGHT);
            break;
        case SHAPE_CIRCLE:
            printf("Enter new parameters:\n");
            s->params.circle.xc = get_int("  New Center X (0 to 49): ", 0, WIDTH - 1);
            s->params.circle.yc = get_int("  New Center Y (0 to 19): ", 0, HEIGHT - 1);
            s->params.circle.r = get_int("  New Radius (0 to 50): ", 0, WIDTH);
            break;
        case SHAPE_TRIANGLE:
            printf("Enter new parameters:\n");
            s->params.triangle.x1 = get_int("  New X1 (0 to 49): ", 0, WIDTH - 1);
            s->params.triangle.y1 = get_int("  New Y1 (0 to 19): ", 0, HEIGHT - 1);
            s->params.triangle.x2 = get_int("  New X2 (0 to 49): ", 0, WIDTH - 1);
            s->params.triangle.y2 = get_int("  New Y2 (0 to 19): ", 0, HEIGHT - 1);
            s->params.triangle.x3 = get_int("  New X3 (0 to 49): ", 0, WIDTH - 1);
            s->params.triangle.y3 = get_int("  New Y3 (0 to 19): ", 0, HEIGHT - 1);
            break;
    }
    printf("\033[1;32mShape modified successfully!\033[0m\n");
}

int main() {
    Shape shapes[MAX_SHAPES];
    int shape_count = 0;
    char canvas[HEIGHT][WIDTH];

    // Enable ANSI console coloring support if needed on Windows (standard escapes are used)
    printf("\033[1;32m=== Welcome to the 2D Graphics Editor ===\033[0m\n");

    while (1) {
        printf("\n\033[1;34m===========================================\033[0m\n");
        printf("\033[1;35m               MAIN MENU                   \033[0m\n");
        printf("\033[1;34m===========================================\033[0m\n");
        printf("1. Display Canvas\n");
        printf("2. Add a Shape (Line, Rect, Circle, Tri)\n");
        printf("3. Delete a Shape\n");
        printf("4. Modify a Shape\n");
        printf("5. List All Shapes\n");
        printf("6. Clear Canvas (Delete All Shapes)\n");
        printf("7. Exit\n");
        printf("\033[1;34m===========================================\033[0m\n");

        int choice = get_int("Enter your choice (1-7): ", 1, 7);

        switch (choice) {
            case 1:
                render_scene(shapes, shape_count, canvas);
                printf("\n\033[1;36m--- Rendering Canvas ---\033[0m\n");
                display_canvas(canvas);
                break;
            case 2:
                add_shape_flow(shapes, &shape_count);
                render_scene(shapes, shape_count, canvas);
                display_canvas(canvas);
                break;
            case 3:
                delete_shape_flow(shapes, &shape_count);
                render_scene(shapes, shape_count, canvas);
                display_canvas(canvas);
                break;
            case 4:
                modify_shape_flow(shapes, shape_count);
                render_scene(shapes, shape_count, canvas);
                display_canvas(canvas);
                break;
            case 5:
                if (shape_count == 0) {
                    printf("\033[1;33mNo shapes drawn on the canvas yet.\033[0m\n");
                } else {
                    printf("\n\033[1;36m--- Active Shapes List ---\033[0m\n");
                    for (int i = 0; i < shape_count; i++) {
                        print_shape_info(i + 1, shapes[i]);
                    }
                }
                break;
            case 6:
                if (shape_count == 0) {
                    printf("\033[1;33mCanvas is already clear.\033[0m\n");
                } else {
                    shape_count = 0;
                    printf("\033[1;32mAll shapes deleted. Canvas cleared.\033[0m\n");
                    render_scene(shapes, shape_count, canvas);
                    display_canvas(canvas);
                }
                break;
            case 7:
                printf("\nThank you for using the 2D Graphics Editor. Goodbye!\n");
                return 0;
        }
    }
}
