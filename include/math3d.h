#ifndef MATH3D_H
#define MATH3D_H

#include <math.h>

// 3D vector type with both Cartesian and spherical representations
typedef struct {
    float x, y, z;       // Cartesian coordinates
    float r, theta, phi; // Spherical coordinates (optional use)
} vec3_t;

// 4×4 matrix in column-major order (OpenGL style)
typedef struct {
    float m[16];
} mat4_t;

// Construct a 3D vector from spherical coordinates
vec3_t vec3_from_spherical(float r, float theta, float phi);

// Fast normalization (returns a unit vector in same direction)
vec3_t vec3_normalize_fast(vec3_t v);

// Spherical linear interpolation between vectors a and b
vec3_t vec3_slerp(vec3_t a, vec3_t b, float t);

// Update Cartesian values from spherical
void vec3_update_cartesian(vec3_t* v);

// Update spherical values from Cartesian
void vec3_update_spherical(vec3_t* v);

// Identity matrix (no transformation)
mat4_t mat4_identity();

// Translation matrix
mat4_t mat4_translate(float tx, float ty, float tz);

// Scaling matrix
mat4_t mat4_scale(float sx, float sy, float sz);

// Combined rotation matrix (rotate in XYZ order)
mat4_t mat4_rotate_xyz(float rx, float ry, float rz);

// Perspective projection matrix with asymmetric frustum
mat4_t mat4_frustum_asymmetric(float l, float r, float b, float t, float n, float f);

// Matrix multiplication (a × b)
mat4_t mat4_multiply(mat4_t a, mat4_t b);

#endif
