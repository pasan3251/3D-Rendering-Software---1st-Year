#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tiny3d.h"

#define PI 3.14159265f

int main() {
    int total_frames = 120;

    for (int frame = 0; frame < total_frames; ++frame) {
        // Output filename for each frame
        char filename[64];
        snprintf(filename, sizeof(filename), "tests/test_frames/test_pipeline/frame_%03d.ppm", frame);

        // Create drawing canvas
        canvas_t* canvas = create_canvas(400, 400);

        // Load mesh (soccerball.obj)
        mesh_t* mesh = load_obj_mesh("build/soccerball.obj");
        if (!mesh) {
            fprintf(stderr, "Failed to load OBJ file\n");
            return 1;
        }

        // Use fractional time to make animation smooth and seamless
        float t = (float)frame / total_frames;
        float angle = t * 2.0f * PI;

        // Camera "look direction" that orbits horizontally and oscillates vertically
        vec3_t look_dir = {
            sinf(angle),        // horizontal orbit
            cosf(angle) * 0.5f, // vertical bounce
            -1.0f,              // looking forward in -Z
            0, 0, 0
        };
        look_dir = vec3_normalize_fast(look_dir);

        // Build view rotation matrix to face look_dir
        vec3_t up = {0, 1, 0, 0, 0, 0};
        vec3_t z = vec3_normalize_fast((vec3_t){
            -look_dir.x, -look_dir.y, -look_dir.z, 0, 0, 0
        });
        // Compute the X axis of the camera from the up and Z vectors
        vec3_t x = vec3_normalize_fast((vec3_t){
            up.y * z.z - up.z * z.y,
            up.z * z.x - up.x * z.z,
            up.x * z.y - up.y * z.x, 0, 0, 0
        });

        // Suppress potential false warning about uninitialized use of 'x'
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

        // Compute the Y axis using cross product of Z and X
        vec3_t y = vec3_normalize_fast((vec3_t){
            z.y * x.z - z.z * x.y,
            z.z * x.x - z.x * x.z,
            z.x * x.y - z.y * x.x, 0, 0, 0
        });

        #pragma GCC diagnostic pop


        // Compose rotation matrix from basis vectors
        mat4_t rotation = mat4_identity();
        rotation.m[0] = x.x; rotation.m[4] = x.y; rotation.m[8]  = x.z;
        rotation.m[1] = y.x; rotation.m[5] = y.y; rotation.m[9]  = y.z;
        rotation.m[2] = z.x; rotation.m[6] = z.y; rotation.m[10] = z.z;

        // Apply scale and rotation for model matrix
        mat4_t scale = mat4_scale(2.0f, 2.0f, 2.0f);
        mat4_t model_matrix = mat4_multiply(rotation, scale);

        // Setup view and projection
        mat4_t view = mat4_translate(0, 0, -5);
        mat4_t proj = mat4_frustum_asymmetric(-1, 1, -1, 1, 1, 10);

        // MVP matrix = projection * view * model
        mat4_t mv = mat4_multiply(view, model_matrix);
        mat4_t mvp = mat4_multiply(proj, mv);

        // Render mesh using full model and projection info
        render_wireframe(canvas, mesh, model_matrix, mvp);

        // Save frame to disk
        save_canvas_as_ppm(canvas, filename);

        // Clean up
        free_canvas(canvas);
        free(mesh->vertices);
        free(mesh->edges);
        free(mesh);
    }

    return 0;
}
