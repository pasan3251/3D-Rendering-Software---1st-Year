#include "lighting.h"

// Compute Lambertian intensity (dot product of edge direction and light direction)
// This is used to determine how much light hits an edge based on its orientation
float lambert_intensity(vec3_t edge_dir, vec3_t light_dir) {
    // Dot product: measures cosine of the angle between the two vectors
    float dot = edge_dir.x * light_dir.x +
                edge_dir.y * light_dir.y +
                edge_dir.z * light_dir.z;

    // Clamp the result to non-negative values (no negative light)
    return fmaxf(0.0f, dot);
}
