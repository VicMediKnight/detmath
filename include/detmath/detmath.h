/**
 * @file detmath.h
 * @brief Top-level umbrella header for the detmath deterministic math library.
 *
 * Includes all public scalar definitions, algebraic primitives, and inline
 * mathematical operations.
 */

#ifndef DETMATH_DETMATH_H
#define DETMATH_DETMATH_H

/* ========================================================================== */
/* Library Version                                                            */
/* ========================================================================== */

#define DETMATH_VERSION_MAJOR 0
#define DETMATH_VERSION_MINOR 1
#define DETMATH_VERSION_PATCH 0

/* ========================================================================== */
/* Module Headers                                                             */
/* ========================================================================== */

/* clang-format off */
#include "detmath/dtm_types.h" /* IWYU pragma: export */
#include "detmath/dtm_vec3.h"  /* IWYU pragma: export */
//#include "detmath/dtm_quat.h"  /* IWYU pragma: export */
//#include "detmath/dtm_mat3.h"  /* IWYU pragma: export */
/* clang-format on */

#endif /* DETMATH_DETMATH_H */
