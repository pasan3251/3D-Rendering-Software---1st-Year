#include "renderer.h"
#include "lighting.h"
#include <stdlib.h>
#include <math.h>

// Struct for holding projected edge data used during rendering
typedef struct {
    vec3_t p0, p1;   // Screen-space projected endpoints of the edge
    float depth;     // Average Z value used for depth sorting
    int edge_idx;    // Index of the edge in the mesh edge array
} edge_proj_t;

// Transform a 3D vertex using a matrix and return screen-space coordinates
vec3_t project_vertex(vec3_t v, mat4_t transform, int sw, int sh) {
    // Apply matrix transformation
    float x = v.x * transform.m[0] + v.y * transform.m[4] + v.z * transform.m[8]  + transform.m[12];
    float y = v.x * transform.m[1] + v.y * transform.m[5] + v.z * transform.m[9]  + transform.m[13];
    float z = v.x * transform.m[2] + v.y * transform.m[6] + v.z * transform.m[10] + transform.m[14];
    float w = v.x * transform.m[3] + v.y * transform.m[7] + v.z * transform.m[11] + transform.m[15];

    // Normalize by w (perspective divide)
    x /= w;
    y /= w;

    // Map to screen space [0, screen_width] and [0, screen_height]
    return (vec3_t){
        .x = (x + 1.0f) * 0.5f * sw,
        .y = (y + 1.0f) * 0.5f * sh,
        .z = z
    };
}

// Helper: Discard edges outside a circular viewport (to reduce clutter)
int clip_to_circular_viewport(canvas_t* c, float x, float y) {
    float cx = c->width / 2.0f;
    float cy = c->height / 2.0f;
    float dx = x - cx, dy = y - cy;
    return (dx * dx + dy * dy <= (cx * cx));
}

// Used by qsort to sort edges in back-to-front order (descending Z)
int compare_edges_by_depth(const void* a, const void* b) {
    float da = ((edge_proj_t*)a)->depth;
    float db = ((edge_proj_t*)b)->depth;
    return (da < db) - (da > db); // Descending sort
}

// Main rendering function: draws the mesh wireframe with lighting and thickness
void render_wireframe(canvas_t* c, mesh_t* m, mat4_t model_matrix, mat4_t mvp_matrix) {
    // === Step 1: Project all vertices to screen space ===
    vec3_t* projected = malloc(sizeof(vec3_t) * m->vertex_count);
    for (int i = 0; i < m->vertex_count; ++i) {
        projected[i] = project_vertex(m->vertices[i], mvp_matrix, c->width, c->height);
    }

    // === Step 2: Build edge list with depth for sorting ===
    edge_proj_t* edge_list = malloc(sizeof(edge_proj_t) * m->edge_count);
    int count = 0;
    for (int i = 0; i < m->edge_count; ++i) {
        vec3_t p0 = projected[m->edges[i][0]];
        vec3_t p1 = projected[m->edges[i][1]];

        // Only keep visible or partially visible edges
        if (clip_to_circular_viewport(c, p0.x, p0.y) || clip_to_circular_viewport(c, p1.x, p1.y)) {
            edge_list[count++] = (edge_proj_t){
                .p0 = p0,
                .p1 = p1,
                .depth = (p0.z + p1.z) * 0.5f,
                .edge_idx = i
            };
        }
    }

    // === Step 3: Sort edges back-to-front ===
    qsort(edge_list, count, sizeof(edge_proj_t), compare_edges_by_depth);

    // === Step 4: Lighting direction (from camera looking forward) ===
    vec3_t light_dir = vec3_normalize_fast((vec3_t){ 0.0f, 0.0f, -1.0f, 0, 0, 0 });

    // === Step 5: Render each edge ===
    for (int i = 0; i < count; ++i) {
        int e = edge_list[i].edge_idx;
        int idx0 = m->edges[e][0];
        int idx1 = m->edges[e][1];

        // Get the original (object-space) vertices
        vec3_t v0_obj = m->vertices[idx0];
        vec3_t v1_obj = m->vertices[idx1];

        // Transform to world space using model matrix
        vec3_t v0 = {
            .x = v0_obj.x * model_matrix.m[0] + v0_obj.y * model_matrix.m[4] + v0_obj.z * model_matrix.m[8]  + model_matrix.m[12],
            .y = v0_obj.x * model_matrix.m[1] + v0_obj.y * model_matrix.m[5] + v0_obj.z * model_matrix.m[9]  + model_matrix.m[13],
            .z = v0_obj.x * model_matrix.m[2] + v0_obj.y * model_matrix.m[6] + v0_obj.z * model_matrix.m[10] + model_matrix.m[14]
        };
        vec3_t v1 = {
            .x = v1_obj.x * model_matrix.m[0] + v1_obj.y * model_matrix.m[4] + v1_obj.z * model_matrix.m[8]  + model_matrix.m[12],
            .y = v1_obj.x * model_matrix.m[1] + v1_obj.y * model_matrix.m[5] + v1_obj.z * model_matrix.m[9]  + model_matrix.m[13],
            .z = v1_obj.x * model_matrix.m[2] + v1_obj.y * model_matrix.m[6] + v1_obj.z * model_matrix.m[10] + model_matrix.m[14]
        };

        // Compute normalized direction of the edge in world space
        vec3_t edge_dir = vec3_normalize_fast((vec3_t){
            v1.x - v0.x,
            v1.y - v0.y,
            v1.z - v0.z,
            0, 0, 0
        });

        // Lambertian lighting: dot product between edge direction and light direction
        float intensity = lambert_intensity(edge_dir, light_dir);

        // Gamma correction and clamp to avoid full black
        intensity = powf(fmaxf(intensity, 0.05f), 0.8f);

        // Thickness based on how dark the edge is (back edges = thicker)
        float thickness = 1.0f + (1.0f - intensity) * 1.5f;

        // Draw the line with calculated intensity and thickness
        draw_line_f(c, edge_list[i].p0.x, edge_list[i].p0.y,
                       edge_list[i].p1.x, edge_list[i].p1.y,
                       (0.6f - intensity), thickness);
    }

    // Free allocated memory
    free(edge_list);
    free(projected);
}
