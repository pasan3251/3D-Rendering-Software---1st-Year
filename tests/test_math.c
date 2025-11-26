#include <math.h>
#include <stdio.h>

#include "tiny3d.h"


#define PI 3.14159265f

// Define a cube with 8 vertices and 12 edges
vec3_t cube_vertices[8] = {
    {-1, -1, -1, 0, 0, 0}, {1, -1, -1, 0, 0, 0},
    {1, 1, -1, 0, 0, 0},  {-1, 1, -1, 0, 0, 0},
    {-1, -1, 1, 0, 0, 0}, {1, -1, 1, 0, 0, 0},
    {1, 1, 1, 0, 0, 0},   {-1, 1, 1, 0, 0, 0}
};

// Define edges connecting the vertices of the cube
int cube_edges[12][2] = {
    {0,1}, {1,2}, {2,3}, {3,0},
    {4,5}, {5,6}, {6,7}, {7,4},
    {0,4}, {1,5}, {2,6}, {3,7}
};

int main() {
    int total_frames = 120;

    for (int frame = 0; frame < total_frames; ++frame) {
        // Generate a unique filename for each frame
        char filename[64];
        snprintf(filename, sizeof(filename), "tests/test_frames/test_math/frame_%03d.ppm", frame);

        // Create a canvas for rendering
        canvas_t* canvas = create_canvas(400, 400);

        // Define the cube mesh
        mesh_t cube = {
            .vertices = cube_vertices,
            .vertex_count = 8,
            .edges = cube_edges,
            .edge_count = 12
        };

        // Use frame / total_frames for smooth loop (no duplicate final frame)
        float t = (float)frame / total_frames;
        float angle = t * 2.0f * PI;

        // Create a rotation matrix for the cube
        mat4_t model = mat4_rotate_xyz(angle, angle, 0);
        mat4_t view = mat4_translate(0, 0, -5);     // Move the camera back
        mat4_t proj = mat4_frustum_asymmetric(-1, 1, -1, 1, 1, 10); // Perspective projection

        // Combine the view and model matrices
        mat4_t mv = mat4_multiply(view, model);
        // Combine the model-view and projection matrices
        //(For wireframe rendering, we don't need the MVP matrix for lighting)
        mat4_t mvp = mat4_multiply(proj, mv);

        // Basic wireframe rendering (no thickness or lighting)
        render_wireframe(canvas, &cube, model, mvp);
    
        // Save the rendered canvas as a PPM file
        save_canvas_as_ppm(canvas, filename);
        free_canvas(canvas);
    }

    return 0;
}
