#ifndef RENDERER_H
#define RENDERER_H

#include "canvas.h"
#include "math3d.h"

// Structure representing a 3D mesh with vertices and edges
typedef struct {
    vec3_t* vertices;      // Array of 3D vertex positions
    int vertex_count;      // Number of vertices
    int (*edges)[2];       // Array of edges (pairs of vertex indices)
    int edge_count;        // Number of edges
} mesh_t;

// Projects a 3D point using a transformation matrix and maps it to 2D screen space
vec3_t project_vertex(vec3_t v, mat4_t transform, int screen_width, int screen_height);

// Renders a wireframe model on the canvas using the given model and MVP matrices
void render_wireframe(canvas_t* canvas, mesh_t* mesh, mat4_t model_matrix, mat4_t mvp_matrix);

// Optional clipping function to restrict drawing to a circular viewport (e.g., for stylized rendering)
int clip_to_circular_viewport(canvas_t* c, float x, float y);

#endif
