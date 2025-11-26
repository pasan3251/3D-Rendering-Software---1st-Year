#ifndef LIGHTING_H
#define LIGHTING_H

#include "math3d.h"

/**
 * Computes Lambertian (diffuse) lighting intensity for a 3D edge.
 *
 * This function returns the brightness of an edge based on its alignment
 * with a given light direction, using the dot product:
 *
 *     intensity = max(0, dot(edge_dir, light_dir))
 *
 * Parameters:
 *   edge_dir  - normalized direction vector of the edge (world or object space)
 *   light_dir - normalized direction vector of the light (typically camera-facing)
 *
 * Returns:
 *   A float value from 0.0 (completely dark) to 1.0 (fully lit).
 */
float lambert_intensity(vec3_t edge_dir, vec3_t light_dir);

#endif // LIGHTING_H
