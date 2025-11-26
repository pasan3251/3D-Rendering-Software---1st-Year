#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "canvas.h"

// Create and initialize a blank canvas with given width and height
canvas_t* create_canvas(int width, int height) {
    canvas_t* c = malloc(sizeof(canvas_t));           // Allocate memory for the canvas struct
    c->width = width;
    c->height = height;
    c->pixels = calloc(width * height, sizeof(float)); // Allocate and zero-initialize pixel buffer
    return c;
}

// Free all memory associated with the canvas
void free_canvas(canvas_t* c) {
    free(c->pixels); // Free pixel buffer first
    free(c);         // Then free the canvas structure itself
}

// Set a pixel on the canvas using bilinear blending for smoothness
void set_pixel_f(canvas_t* c, float x, float y, float intensity) {
    // Clamp intensity to the valid range [0.0, 1.0]
    if (intensity < 0.0f) intensity = 0.0f;
    if (intensity > 1.0f) intensity = 1.0f;

    int x0 = floorf(x);
    int y0 = floorf(y);
    float dx = x - x0;
    float dy = y - y0;

    // Blend intensity with surrounding 4 neighboring pixels
    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j <= 1; ++j) {
            int xi = x0 + i;
            int yj = y0 + j;

            // Ensure the coordinates are within the canvas bounds
            if (xi >= 0 && xi < c->width && yj >= 0 && yj < c->height) {
                float weight = (1 - fabsf(dx - i)) * (1 - fabsf(dy - j)); // Bilinear weight
                int idx = yj * c->width + xi;
                c->pixels[idx] += intensity * weight;

                // Clamp to 1.0 maximum brightness
                if (c->pixels[idx] > 1.0f) c->pixels[idx] = 1.0f;
            }
        }
    }
}

// Draw an anti-aliased line with floating-point precision and adjustable thickness
void draw_line_f(canvas_t* c, float x0, float y0, float x1, float y1, float intensity, float thickness) {
    int steps = (int)fmaxf(fabsf(x1 - x0), fabsf(y1 - y0));
    if (steps == 0) return;

    float dx = (x1 - x0) / steps;
    float dy = (y1 - y0) / steps;

    // Perpendicular offset direction for thickness
    float length = sqrtf(dx * dx + dy * dy);
    float offset_x = -dy / length;  // Perpendicular vector
    float offset_y = dx / length;

    int half_thick = (int)(thickness / 2.0f + 0.5f);

    for (int t = -half_thick; t <= half_thick; ++t) {
        float x = x0 + t * offset_x;
        float y = y0 + t * offset_y;
        for (int i = 0; i <= steps; ++i) {
            set_pixel_f(c, x, y, intensity);
            x += dx;
            y += dy;
        }
    }
}

// Save the canvas to a file in PPM format (ASCII, P3 grayscale)
void save_canvas_as_ppm(canvas_t* c, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) return;

    // Write PPM header
    fprintf(f, "P3\n%d %d\n255\n", c->width, c->height);

    // Write pixel data as RGB triplets
    for (int y = 0; y < c->height; ++y) {
        for (int x = 0; x < c->width; ++x) {
            int gray = (int)(c->pixels[y * c->width + x] * 255.0f);
            if (gray > 255) gray = 255;
            fprintf(f, "%d %d %d  ", gray, gray, gray); // grayscale RGB
        }
        fprintf(f, "\n");
    }

    fclose(f);
}
