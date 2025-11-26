#include "math3d.h"

/// Convert spherical coordinates (r, theta, phi) to cartesian coordinates (x, y, z)
vec3_t vec3_from_spherical(float r, float theta, float phi) {
    vec3_t v;

    v.r = r;
    v.theta = theta;
    v.phi = phi;

    // Conversion to Cartesian coordinates
    v.x = r * sinf(theta) * cosf(phi);
    v.y = r * sinf(theta) * sinf(phi);
    v.z = r * cosf(theta);

    return v;
}

/// Fast normalization of a vector using inverse square root
vec3_t vec3_normalize_fast(vec3_t v) {
    float inv_len = 1.0f / sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
    v.x *= inv_len;
    v.y *= inv_len;
    v.z *= inv_len;
    return v;
}

/// Spherical linear interpolation between two vectors
vec3_t vec3_slerp(vec3_t a, vec3_t b, float t) {
    float dot = a.x*b.x + a.y*b.y + a.z*b.z;
    dot = fmaxf(fminf(dot, 1.0f), -1.0f);  // Clamp to valid acos range

    float theta = acosf(dot) * t;

    // Orthogonal relative vector to 'a'
    vec3_t rel = {
        b.x - a.x * dot,
        b.y - a.y * dot,
        b.z - a.z * dot,
        0, 0, 0
    };
    rel = vec3_normalize_fast(rel);

    // Interpolated result
    vec3_t out = {
        a.x * cosf(theta) + rel.x * sinf(theta),
        a.y * cosf(theta) + rel.y * sinf(theta),
        a.z * cosf(theta) + rel.z * sinf(theta),
        0, 0, 0
    };

    return vec3_normalize_fast(out);
}

/// Return a 4x4 identity matrix
mat4_t mat4_identity() {
    mat4_t m = {0};
    m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
    return m;
}

/// Create a translation matrix to move objects by (tx, ty, tz)
mat4_t mat4_translate(float tx, float ty, float tz) {
    mat4_t m = mat4_identity();
    m.m[12] = tx;
    m.m[13] = ty;
    m.m[14] = tz;
    return m;
}

/// Create a scaling matrix to scale objects by (sx, sy, sz)
mat4_t mat4_scale(float sx, float sy, float sz) {
    mat4_t m = {0};
    m.m[0] = sx;
    m.m[5] = sy;
    m.m[10] = sz;
    m.m[15] = 1.0f;
    return m;
}

/// Create a combined rotation matrix for XYZ rotations
mat4_t mat4_rotate_xyz(float rx, float ry, float rz) {
    mat4_t m = mat4_identity();

    float cx = cosf(rx), sx = sinf(rx);
    float cy = cosf(ry), sy = sinf(ry);
    float cz = cosf(rz), sz = sinf(rz);

    // Combined rotation in XYZ order
    m.m[0] = cy * cz;
    m.m[1] = sx * sy * cz - cx * sz;
    m.m[2] = cx * sy * cz + sx * sz;

    m.m[4] = cy * sz;
    m.m[5] = sx * sy * sz + cx * cz;
    m.m[6] = cx * sy * sz - sx * cz;

    m.m[8] = -sy;
    m.m[9] = sx * cy;
    m.m[10] = cx * cy;

    return m;
}

/// Create a perspective projection matrix using an asymmetric frustum
mat4_t mat4_frustum_asymmetric(float l, float r, float b, float t, float n, float f) {
    mat4_t m = {0};
    m.m[0] = 2 * n / (r - l);
    m.m[5] = 2 * n / (t - b);
    m.m[8] = (r + l) / (r - l);
    m.m[9] = (t + b) / (t - b);
    m.m[10] = -(f + n) / (f - n);
    m.m[11] = -1;
    m.m[14] = -2 * f * n / (f - n);
    return m;
}

/// Multiply two 4x4 matrices (column-major order)
mat4_t mat4_multiply(mat4_t a, mat4_t b) {
    mat4_t result = {0};

    // For each column of result
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            for (int i = 0; i < 4; i++) {
                result.m[col*4 + row] += a.m[i*4 + row] * b.m[col*4 + i];
            }
        }
    }

    return result;
}

/// Update the Cartesian (x, y, z) components from spherical (r, theta, phi)
void vec3_update_cartesian(vec3_t* v) {
    v->x = v->r * sinf(v->theta) * cosf(v->phi);
    v->y = v->r * sinf(v->theta) * sinf(v->phi);
    v->z = v->r * cosf(v->theta);
}

/// Update the spherical (r, theta, phi) components from Cartesian (x, y, z)
void vec3_update_spherical(vec3_t* v) {
    v->r = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->theta = (v->r == 0.0f) ? 0.0f : acosf(v->z / v->r);
    v->phi = atan2f(v->y, v->x);
}
