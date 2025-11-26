#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tiny3d.h" // Header to include all rendering/geometry functionality

#define PI 3.14159265f

int main() {
    // === Draw clock face ===
    // Create a 300x300 canvas
    canvas_t* c = create_canvas(300, 300);
    float cx = 150, cy = 150; // Center of the clock

    // Draw radial lines every 15 degrees to simulate clock ticks
    for (int angle = 0; angle < 360; angle += 15) {
        float rad = angle * M_PI / 180.0f;
        float x = cx + 120 * cosf(rad);
        float y = cy + 120 * sinf(rad);
        draw_line_f(c, cx, cy, x, y, 1.0f, 1.5f); // Use thickness = 1.5f
    }

    // Save the static clockface image
    save_canvas_as_ppm(c, "demo/output/clockface.ppm");
    free_canvas(c); // Clean up

    // === Create animation frames of two orbiting soccerballs ===
    for (int frame = 0; frame < 120; ++frame) {
        char filename[64];
        snprintf(filename, sizeof(filename), "demo/output/frames/frame_%03d.ppm", frame);

        // Create new canvas for this frame
        canvas_t* canvas = create_canvas(500, 500);

        // Load the soccerball OBJ mesh
        mesh_t* mesh = load_obj_mesh("build/soccerball.obj");
        if (!mesh) {
            fprintf(stderr, "Failed to load OBJ file\n");
            return 1;
        }

        // Normalized time value for 0–1 over all frames
        float t = (float)frame / 119.0f;

        // Angle around circular path
        float angle = t * 2.0f * PI;

        // Amount of local spin (object rotation)
        float spin = t * 2.0f * PI;

        float radius = 2.0f;
        float height_amplitude = 1.0f;

        // First object: move along circular orbital path
        vec3_t pos1 = {
            radius * cosf(angle),                      // x
            height_amplitude * sinf(angle * 2),        // y (oscillates up/down)
            radius * sinf(angle),                      // z
            0, 0, 0
        };

        // Second object: offset by 180 degrees (PI radians) for opposite orbit
        vec3_t pos2 = {
            radius * cosf(angle + PI),
            height_amplitude * sinf((angle + PI) * 2),
            radius * sinf(angle + PI),
            0, 0, 0
        };

        // Common transformations
        mat4_t scale = mat4_scale(1.5f, 1.5f, 1.5f);           // Scale up the model
        mat4_t view  = mat4_translate(0, 0, -6);               // Move camera back
        mat4_t proj  = mat4_frustum_asymmetric(-1, 1, -1, 1, 1, 10); // Perspective projection

        // === Object 1: clockwise spin ===
        mat4_t rot1   = mat4_rotate_xyz(-spin, -spin, -spin);
        mat4_t model1 = mat4_multiply(mat4_translate(pos1.x, pos1.y, pos1.z),
                                      mat4_multiply(rot1, scale));
        mat4_t mvp1   = mat4_multiply(proj, mat4_multiply(view, model1));

        // Render object 1
        render_wireframe(canvas, mesh, model1, mvp1);

        // === Object 2: counter-clockwise spin ===
        mat4_t rot2   = mat4_rotate_xyz(spin, spin, spin);
        mat4_t model2 = mat4_multiply(mat4_translate(pos2.x, pos2.y, pos2.z),
                                      mat4_multiply(rot2, scale));
        mat4_t mvp2   = mat4_multiply(proj, mat4_multiply(view, model2));

        // Render object 2
        render_wireframe(canvas, mesh, model2, mvp2);

        // Save the frame image as PPM
        save_canvas_as_ppm(canvas, filename);

        // Cleanup for the frame
        free_canvas(canvas);
        free(mesh->vertices);
        free(mesh->edges);
        free(mesh);
    }

    return 0;
}
