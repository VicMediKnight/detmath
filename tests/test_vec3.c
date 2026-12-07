/**
 * @file test_vec3.c
 * @brief Unit tests for 3D Euclidean vector operations (dtm_vec3.h).
 */

#include "test_common.h"

/* ========================================================================== */
/* Unit Tests                                                                 */
/* ========================================================================== */

/**
 * @brief Verifies all dtm_vec3_t operations across nominal and edge-case
 * inputs.
 */
static void test_vec3(void) {
  const dtm_vec3_t a = {DTM_REAL(1.0), DTM_REAL(2.0), DTM_REAL(3.0)};
  const dtm_vec3_t b = {DTM_EPSILON * DTM_REAL(0.1),
                        DTM_EPSILON * DTM_REAL(0.1),
                        DTM_EPSILON * DTM_REAL(0.1)};
  const dtm_real_t c = DTM_REAL(1.5);
  const dtm_vec3_t d = {DTM_EPSILON * DTM_REAL(0.1), DTM_REAL(0.0),
                        DTM_REAL(1057785.0)};
  const dtm_vec3_t e = {DTM_REAL(4.0), DTM_REAL(-5.0), DTM_REAL(6.0)};

  dtm_vec3_t v_expected = {0};
  dtm_real_t s_expected = DTM_REAL(0.0);

  /* Zero vector */
  ASSERT_VEC3_NEAR(dtm_vec3_zero(), v_expected, DTM_EPSILON);

  /* Vector negation */
  v_expected = (dtm_vec3_t){.x = -a.x, .y = -a.y, .z = -a.z};
  ASSERT_VEC3_NEAR(dtm_vec3_neg(a), v_expected, DTM_EPSILON);

  /* Vector addition */
  v_expected = (dtm_vec3_t){.x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z};
  ASSERT_VEC3_NEAR(dtm_vec3_add(a, b), v_expected, DTM_EPSILON);

  /* Vector subtraction */
  v_expected = (dtm_vec3_t){.x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z};
  ASSERT_VEC3_NEAR(dtm_vec3_sub(a, b), v_expected, DTM_EPSILON);

  /* Scalar multiplication */
  v_expected = (dtm_vec3_t){.x = c * a.x, .y = c * a.y, .z = c * a.z};
  ASSERT_VEC3_NEAR(dtm_vec3_scalm(c, a), v_expected, DTM_EPSILON);

  /* Squared Euclidean norm */
  s_expected = a.x * a.x + a.y * a.y + a.z * a.z;
  ASSERT_REAL_NEAR(dtm_vec3_norm_sq(a), s_expected, DTM_EPSILON);

  /* Euclidean norm */
  s_expected = DTM_SQRT(s_expected);
  ASSERT_REAL_NEAR(dtm_vec3_norm(a), s_expected, DTM_EPSILON);

  /* Normalization (nominal, near-zero threshold, and large-magnitude inputs) */
  v_expected = (dtm_vec3_t){
      .x = a.x / s_expected, .y = a.y / s_expected, .z = a.z / s_expected};
  ASSERT_VEC3_NEAR(dtm_vec3_normalize(a), v_expected, DTM_EPSILON);
  ASSERT_VEC3_NEAR(dtm_vec3_normalize(b), dtm_vec3_zero(), DTM_EPSILON);

  v_expected = (dtm_vec3_t){DTM_REAL(0.0), DTM_REAL(0.0), DTM_REAL(1.0)};
  ASSERT_VEC3_NEAR(dtm_vec3_normalize(d), v_expected, DTM_EPSILON);

  /* Dot product (nominal, orthogonal zero vector, and small-scale inputs) */
  s_expected = a.x * e.x + a.y * e.y + a.z * e.z;
  ASSERT_REAL_NEAR(dtm_vec3_dot(a, e), s_expected, DTM_EPSILON);
  ASSERT_REAL_NEAR(dtm_vec3_dot(a, dtm_vec3_zero()), DTM_REAL(0.0),
                   DTM_EPSILON);
  s_expected = d.x * b.x + d.y * b.y + d.z * b.z;
  ASSERT_REAL_NEAR(dtm_vec3_dot(d, b), s_expected, DTM_EPSILON);

  /* Cross product (right-hand rule, anticommutativity, self-cross, and general)
   */
  const dtm_vec3_t ex = {DTM_REAL(1.0), DTM_REAL(0.0), DTM_REAL(0.0)};
  const dtm_vec3_t ey = {DTM_REAL(0.0), DTM_REAL(1.0), DTM_REAL(0.0)};
  const dtm_vec3_t ez = {DTM_REAL(0.0), DTM_REAL(0.0), DTM_REAL(1.0)};

  ASSERT_VEC3_NEAR(dtm_vec3_cross(ex, ey), ez, DTM_EPSILON);
  ASSERT_VEC3_NEAR(dtm_vec3_cross(ey, ex), dtm_vec3_neg(ez), DTM_EPSILON);
  ASSERT_VEC3_NEAR(dtm_vec3_cross(a, a), dtm_vec3_zero(), DTM_EPSILON);

  v_expected = (dtm_vec3_t){.x = a.y * e.z - a.z * e.y,
                            .y = a.z * e.x - a.x * e.z,
                            .z = a.x * e.y - a.y * e.x};
  ASSERT_VEC3_NEAR(dtm_vec3_cross(a, e), v_expected, DTM_EPSILON);

  v_expected = (dtm_vec3_t){.x = d.y * b.z - d.z * b.y,
                            .y = d.z * b.x - d.x * b.z,
                            .z = d.x * b.y - d.y * b.x};
  ASSERT_VEC3_NEAR(dtm_vec3_cross(d, b), v_expected, DTM_EPSILON);
}

/* ========================================================================== */
/* Entry Point                                                                */
/* ========================================================================== */

int main(void) {
  test_vec3();
  return 0;
}
