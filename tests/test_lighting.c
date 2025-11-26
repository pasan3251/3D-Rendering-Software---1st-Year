#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tiny3d.h"

#define PI 3.14159265f

int main() {

    int total_frames = 120; 

    for (int frame = 0; frame < total_frames; ++frame) {
        char filename[64];
        snprintf(filename, sizeof(filename), "tests/test_frames/test_lighting/frame_%03d.ppm", frame);

        canvas_t* canvas = create_canvas(400, 400);

        mesh_t* mesh = load_obj_mesh("build/soccerball.obj");
        if (!mesh) {
            fprintf(stderr, "Failed to load OBJ file\n");
            return 1;
        }

        // Use frame / total_frames for smooth loop (no duplicate final frame)
        float t = (float)frame / total_frames;
        float angle = t * 2.0f * PI;


        vec3_t look_dir = {
            sinf(angle),        // x: horizontal circular
            cosf(angle) * 0.5f, // y: vertical oscillation (half amplitude)
            -1.0f,              // z: toward the object
            0, 0, 0
        };
        look_dir = vec3_normalize_fast(look_dir);

        // Build a rotation matrix to face `look_dir`
        vec3_t up = {0, 1, 0, 0, 0, 0};
        vec3_t z = vec3_normalize_fast((vec3_t){
            -look_dir.x, -look_dir.y, -look_dir.z, 0, 0, 0
        });
        vec3_t x = vec3_normalize_fast((vec3_t){
            up.y * z.z - up.z * z.y,
            up.z * z.x - up.x * z.z,
            up.x * z.y - up.y * z.x, 0, 0, 0
        });
        vec3_t y = vec3_normalize_fast((vec3_t){
            z.y * x.z - z.z * x.y,
            z.z * x.x - z.x * x.z,
            z.x * x.y - z.y * x.x, 0, 0, 0
        });

        mat4_t rotation = mat4_identity();
        rotation.m[0] = x.x; rotation.m[4] = x.y; rotation.m[8]  = x.z;
        rotation.m[1] = y.x; rotation.m[5] = y.y; rotation.m[9]  = y.z;
        rotation.m[2] = z.x; rotation.m[6] = z.y; rotation.m[10] = z.z;

        // Model: apply scale and rotation
        mat4_t scale = mat4_scale(2.0f, 2.0f, 2.0f);
        mat4_t model_matrix = mat4_multiply(rotation, scale);

        // View & Projection
        mat4_t view = mat4_translate(0, 0, -5);
        mat4_t proj = mat4_frustum_asymmetric(-1, 1, -1, 1, 1, 10);

        // Combine for optional full MVP (unused in lighting)
        mat4_t mv = mat4_multiply(view, model_matrix);
        mat4_t mvp = mat4_multiply(proj, mv);  // no longer needed

        // Pass model_matrix for correct lighting
        render_wireframe(canvas, mesh, model_matrix, mvp);

        save_canvas_as_ppm(canvas, filename);
        free_canvas(canvas);
        free(mesh->vertices);
        free(mesh->edges);
        free(mesh);
    }

    return 0;
}
