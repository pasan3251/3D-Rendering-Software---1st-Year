#ifndef ANIMATION_H
#define ANIMATION_H

#include "math3d.h"  // Includes vec3_t definition and math utilities

/**
 * Computes a point on a cubic Bézier curve at time t.
 * 
 * @param p0 First control point (curve starts here)
 * @param p1 Second control point (influences shape)
 * @param p2 Third control point (influences shape)
 * @param p3 Fourth control point (curve ends here)
 * @param t  Time parameter (0 ≤ t ≤ 1)
 * @return   Interpolated vec3_t point on the curve at time t
 */
vec3_t bezier(vec3_t p0, vec3_t p1, vec3_t p2, vec3_t p3, float t);

#endif // ANIMATION_H
