/**
 * @file dtm_types.h
 * @brief Core scalar types, mathematical constants, and algebraic primitives.
 */

#ifndef DETMATH_DTM_TYPES_H
#define DETMATH_DTM_TYPES_H

#include <math.h> /* IWYU pragma: export */
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/* Precision Configuration                                                    */
/* ========================================================================== */

/**
 * @defgroup precision Precision Configuration
 * @brief Compile-time floating-point precision selection.
 *
 * Defaults to 32-bit single precision (float) for hardware FPUs such as
 * ARM Cortex-M4F/M7. Define -DDTM_USE_DOUBLE in the build system to switch
 * the entire library to 64-bit double precision (double).
 * @{
 */
#ifdef DTM_USE_DOUBLE
typedef double dtm_real_t;
#define DTM_REAL(x) ((dtm_real_t)(x))
#define DTM_SIN(x) sin(x)
#define DTM_COS(x) cos(x)
#define DTM_ACOS(x) acos(x)
#define DTM_ASIN(x) asin(x)
#define DTM_ATAN2(y, x) atan2((y), (x))
#define DTM_SQRT(x) sqrt(x)
#define DTM_FABS(x) fabs(x)
#define DTM_EPSILON 1e-12
#else
typedef float dtm_real_t;
#define DTM_REAL(x) ((dtm_real_t)(x))
#define DTM_SIN(x) sinf(x)
#define DTM_COS(x) cosf(x)
#define DTM_ACOS(x) acosf(x)
#define DTM_ASIN(x) asinf(x)
#define DTM_ATAN2(y, x) atan2f((y), (x))
#define DTM_SQRT(x) sqrtf(x)
#define DTM_FABS(x) fabsf(x)
#define DTM_EPSILON 1e-6f
#endif
/** @} */

/* ========================================================================== */
/* Mathematical Constants                                                     */
/* ========================================================================== */

#define DTM_PI DTM_REAL(3.14159265358979323846)
#define DTM_TWO_PI DTM_REAL(6.28318530717958647692)
#define DTM_HALF_PI DTM_REAL(1.57079632679489661923)
#define DTM_DEG_TO_RAD DTM_REAL(0.01745329251994329577)
#define DTM_RAD_TO_DEG DTM_REAL(57.2957795130823208768)

/* ========================================================================== */
/* Core Data Structures                                                       */
/* ========================================================================== */

/**
 * @brief 3D Euclidean vector in Cartesian coordinates.
 */
typedef struct {
  dtm_real_t x; /**< X-axis component */
  dtm_real_t y; /**< Y-axis component */
  dtm_real_t z; /**< Z-axis component */
} dtm_vec3_t;

/**
 * @brief Hamilton quaternion using scalar-last storage (Stevens & Lewis convention).
 *
 * Defined as q = q0 + q1*i + q2*j + q3*k and stored in memory as [q1, q2, q3, q0]^T.
 */
typedef struct {
  dtm_real_t q1; /**< Vector part i-component */
  dtm_real_t q2; /**< Vector part j-component */
  dtm_real_t q3; /**< Vector part k-component */
  dtm_real_t q0; /**< Scalar (real) part */
} dtm_quat_t;

/**
 * @brief 3x3 matrix stored in row-major order (m[row][col]).
 */
typedef struct {
  dtm_real_t m[3][3]; /**< Matrix elements indexed as [row][col] */
} dtm_mat3_t;

#ifdef __cplusplus
}
#endif

#endif /* DETMATH_DTM_TYPES_H */
