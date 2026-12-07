/**
 * @file test_common.h
 * @brief Shared assertion macros and test utilities for detmath unit tests.
 */
#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include "detmath/dtm_vec3.h" /* IWYU pragma: export */
#include <assert.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/* Floating-Point Assertion Macros                                            */
/* ========================================================================== */

/**
 * @brief Asserts that two real scalars are equal within an absolute tolerance.
 */
#define ASSERT_REAL_NEAR(a, b, eps) assert(DTM_FABS((a) - (b)) <= (eps))

/**
 * @brief Asserts that all components of two 3D vectors match within tolerance.
 */
#define ASSERT_VEC3_NEAR(v1, v2, eps)                                          \
  do {                                                                         \
    ASSERT_REAL_NEAR((v1).x, (v2).x, (eps));                                   \
    ASSERT_REAL_NEAR((v1).y, (v2).y, (eps));                                   \
    ASSERT_REAL_NEAR((v1).z, (v2).z, (eps));                                   \
  } while (0)

#ifdef __cplusplus
}
#endif

#endif /* DETMATH_TEST_COMMON_H */
