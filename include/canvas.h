#ifndef CANVAS_H
#define CANVAS_H

// Structure representing a 2D grayscale canvas
typedef struct {
    int width;          // Canvas width in pixels
    int height;         // Canvas height in pixels
    float* pixels;      // Pixel brightness values (0.0 = black, 1.0 = white)
} canvas_t;

/**
 * Allocates and returns a new canvas with the specified width and height.
 * All pixels are initialized to 0.0 (black).
 */
canvas_t* create_canvas(int width, int height);

/**
 * Frees the memory allocated for the canvas.
 */
void free_canvas(canvas_t* canvas);

/**
 * Sets a pixel on the canvas using subpixel precision and bilinear intensity blending.
 * Parameters:
 *   c         - pointer to the canvas
 *   x, y      - coordinates (can be fractional)
 *   intensity - brightness value (0.0 to 1.0)
 */
void set_pixel_f(canvas_t* c, float x, float y, float intensity);

/**
 * Draws an anti-aliased line on the canvas with optional thickness and intensity.
 * Parameters:
 *   x0, y0     - start point of the line
 *   x1, y1     - end point of the line
 *   intensity  - brightness (0.0 to 1.0)
 *   thickness  - thickness in pixels (centered on the line)
 */
void draw_line_f(canvas_t* c, float x0, float y0, float x1, float y1, float intensity, float thickness);

/**
 * Saves the canvas as a PPM (Portable Pixmap) image in ASCII (P3) format.
 * Parameters:
 *   filename - output file path
 */
void save_canvas_as_ppm(canvas_t* c, const char* filename);

#endif // CANVAS_H
