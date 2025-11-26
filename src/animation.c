#include "animation.h"

// Compute a point on a cubic Bezier curve given 4 control points and a parameter t ∈ [0, 1]
vec3_t bezier(vec3_t p0, vec3_t p1, vec3_t p2, vec3_t p3, float t) {
    float u = 1.0f - t;

    // Bernstein basis functions for cubic Bezier curve
    float b0 = u * u * u;         // (1 - t)^3
    float b1 = 3 * u * u * t;     // 3(1 - t)^2 * t
    float b2 = 3 * u * t * t;     // 3(1 - t) * t^2
    float b3 = t * t * t;         // t^3

    // Compute the weighted combination of the control points
    return (vec3_t){
        .x = b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x,
        .y = b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y,
        .z = b0 * p0.z + b1 * p1.z + b2 * p2.z + b3 * p3.z,
        .r = 0, .theta = 0, .phi = 0  // Spherical coordinates reset; recompute if needed
    };
}
