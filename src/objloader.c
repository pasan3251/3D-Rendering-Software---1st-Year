#include "renderer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define INITIAL_CAPACITY 256

/// Load a mesh from a Wavefront OBJ file (.obj) and return a pointer to a dynamically allocated mesh_t
mesh_t* load_obj_mesh(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        perror("Failed to open OBJ file");
        return NULL;
    }

    // Allocate initial space for vertices and edges
    vec3_t* vertices = malloc(INITIAL_CAPACITY * sizeof(vec3_t));
    int vertex_capacity = INITIAL_CAPACITY;
    int vertex_count = 0;

    int (*edges)[2] = malloc(INITIAL_CAPACITY * sizeof(int[2]));
    int edge_capacity = INITIAL_CAPACITY;
    int edge_count = 0;

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), f)) {
        // Parse vertex lines
        if (strncmp(line, "v ", 2) == 0) {
            float x, y, z;
            sscanf(line, "v %f %f %f", &x, &y, &z);
            if (vertex_count >= vertex_capacity) {
                vertex_capacity *= 2;
                vertices = realloc(vertices, vertex_capacity * sizeof(vec3_t));
            }
            vertices[vertex_count++] = (vec3_t){x, y, z, 0, 0, 0};
        }

        // Parse face lines (f ...)
        else if (strncmp(line, "f ", 2) == 0) {
            int indices[8];  // Max 8 vertices per face (quads, hex, etc.)
            int count = 0;
            const char* ptr = line + 2;
            while (*ptr && count < 8) {
                int vi = 0;
                sscanf(ptr, "%d", &vi);
                if (vi > 0) {
                    indices[count++] = vi - 1;  // OBJ is 1-indexed
                }

                // Skip to next space
                while (*ptr && *ptr != ' ') ptr++;
                while (*ptr == ' ') ptr++;
            }

            // Add edges between consecutive vertices in face
            for (int i = 0; i < count; i++) {
                int a = indices[i];
                int b = indices[(i + 1) % count];  // Wrap around
                if (edge_count >= edge_capacity) {
                    edge_capacity *= 2;
                    edges = realloc(edges, edge_capacity * sizeof(int[2]));
                }
                edges[edge_count][0] = a;
                edges[edge_count][1] = b;
                edge_count++;
            }
        }
    }

    fclose(f);

    // Compute bounding box for normalization
    float min_x = vertices[0].x, max_x = vertices[0].x;
    float min_y = vertices[0].y, max_y = vertices[0].y;
    float min_z = vertices[0].z, max_z = vertices[0].z;
    for (int i = 1; i < vertex_count; ++i) {
        if (vertices[i].x < min_x) min_x = vertices[i].x;
        if (vertices[i].x > max_x) max_x = vertices[i].x;
        if (vertices[i].y < min_y) min_y = vertices[i].y;
        if (vertices[i].y > max_y) max_y = vertices[i].y;
        if (vertices[i].z < min_z) min_z = vertices[i].z;
        if (vertices[i].z > max_z) max_z = vertices[i].z;
    }

    // Compute center of bounding box
    float cx = (min_x + max_x) * 0.5f;
    float cy = (min_y + max_y) * 0.5f;
    float cz = (min_z + max_z) * 0.5f;

    // Compute uniform scaling factor (fit into unit cube)
    float scale = 2.0f / fmaxf(fmaxf(max_x - min_x, max_y - min_y), max_z - min_z);

    // Apply translation and scaling to center and normalize mesh
    for (int i = 0; i < vertex_count; ++i) {
        vertices[i].x = (vertices[i].x - cx) * scale;
        vertices[i].y = (vertices[i].y - cy) * scale;
        vertices[i].z = (vertices[i].z - cz) * scale;
    }

    // Package data into mesh_t and return
    mesh_t* mesh = malloc(sizeof(mesh_t));
    mesh->vertex_count = vertex_count;
    mesh->edge_count = edge_count;
    mesh->vertices = vertices;
    mesh->edges = edges;

    return mesh;
}
