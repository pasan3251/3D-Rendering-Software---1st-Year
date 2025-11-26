#ifndef OBJLOADER_H
#define OBJLOADER_H

#include "renderer.h"

// Loads a 3D mesh from a Wavefront .obj file.
// Only vertex positions and face edge connectivity are parsed.
// Returns a pointer to a heap-allocated mesh_t structure.
// The returned mesh must be manually freed (along with its vertices and edges).
mesh_t* load_obj_mesh(const char* filename);

#endif
