/**
 * @file dtm_vec3.h
 * @brief 3D vector operations
 */

#ifndef DETMATH_DTM_VEC3_H
#define DETMATH_DTM_VEC3_H

#include "detmath/dtm_types.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Returns a 3D zero vector (0, 0, 0).
 *
 * @return dtm_vec3_t Zero initialized vector.
 */
static inline dtm_vec3_t dtm_vec3_zero(void) {
  return (dtm_vec3_t){
      .x = DTM_REAL(0.0), .y = DTM_REAL(0.0), .z = DTM_REAL(0.0)};
}

/**
 * @brief negates an input vector
 *
 * @param vec input 3D vector
 * @return dtm_vec3_t negated 3D vector
 */
static inline dtm_vec3_t dtm_vec3_neg(const dtm_vec3_t vec) {
  return (dtm_vec3_t){.x = -vec.x, .y = -vec.y, .z = -vec.z};
}

/**
 * @brief adds two 3D vectors
 *
 * @param vec1 3D input vector
 * @param vec2 3D input vector
 * @return dtm_vec3_t (vec1 + vec2)
 */
static inline dtm_vec3_t dtm_vec3_add(const dtm_vec3_t vec1,
                                      const dtm_vec3_t vec2) {
  dtm_vec3_t res = {
      .x = vec1.x + vec2.x, .y = vec1.y + vec2.y, .z = vec1.z + vec2.z};
  return res;
}

/**
 * @brief Subtracts one 3D vector from another
 *
 * @param vec1 3D vector minuend
 * @param vec2 3D vector subtrahend
 * @return dtm_vec3_t 3D vector (vec1 - vec2)
 */
static inline dtm_vec3_t dtm_vec3_sub(const dtm_vec3_t vec1,
                                      const dtm_vec3_t vec2) {
  dtm_vec3_t res = {
      .x = vec1.x - vec2.x, .y = vec1.y - vec2.y, .z = vec1.z - vec2.z};
  return res;
}

/**
 * @brief Multiplies a scalar with a 3D vector
 *
 * @param scal scalar
 * @param vec 3D vector
 * @return dtm_vec3_t 3D vector (scal .* vec)
 */
static inline dtm_vec3_t dtm_vec3_scalm(const dtm_real_t scal,
                                        const dtm_vec3_t vec) {
  return (dtm_vec3_t){.x = scal * vec.x, .y = scal * vec.y, .z = scal * vec.z};
}

/**
 * @brief Returns the squared norm of a 3D vector
 *
 * @param vec 3D vector
 * @return dtm_real_t squared norm: x² + y² + z²
 */
static inline dtm_real_t dtm_vec3_norm_sq(const dtm_vec3_t vec) {
  return vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
}

/**
 * @brief returns the euclidean norm of a 3D vector
 *
 * @param vec 3D vector
 * @return dtm_real_t euclidean norm
 */
static inline dtm_real_t dtm_vec3_norm(const dtm_vec3_t vec) {
  return DTM_SQRT(dtm_vec3_norm_sq(vec));
}

/**
 * @brief Normalizes a 3D vector with its euclidean norm
 *
 * @param vec 3D vector
 * @return dtm_vec3_t normalized 3D vector
 */
static inline dtm_vec3_t dtm_vec3_normalize(const dtm_vec3_t vec) {
  dtm_real_t nq = dtm_vec3_norm_sq(vec);
  if (nq <= DTM_EPSILON * DTM_EPSILON) {
    return dtm_vec3_zero();
  }
  dtm_real_t inv_norm = DTM_REAL(1.0) / DTM_SQRT(nq);
  return dtm_vec3_scalm(inv_norm, vec);
}

/**
 * @brief Dot product of two 3D vectors
 *
 * @param vec1 3D vector
 * @param vec2 3D vector
 * @return dtm_real_t dot product
 */
static inline dtm_real_t dtm_vec3_dot(const dtm_vec3_t vec1,
                                      const dtm_vec3_t vec2) {
  return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
}

/**
 * @brief Cross product with two 3D vectors
 *
 * @param vec1 3D vector
 * @param vec2 3D vector
 * @return dtm_vec3_t cross product (vec1 cross vec2)
 */
static inline dtm_vec3_t dtm_vec3_cross(const dtm_vec3_t vec1,
                                        const dtm_vec3_t vec2) {
  return (dtm_vec3_t){.x = vec1.y * vec2.z - vec1.z * vec2.y,
                      .y = vec1.z * vec2.x - vec1.x * vec2.z,
                      .z = vec1.x * vec2.y - vec1.y * vec2.x

  };
}

#ifdef __cplusplus
}
#endif

#endif /* DETMATH_DTM_VEC3_H */
