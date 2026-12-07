# rtmath

A deterministic, zero-allocation C17 math library for embedded real-time systems, flight dynamics, and Guidance, Navigation & Control (GNC).

## Features

* **Embedded-First:** No dynamic memory allocation (`malloc`/`free`) and no dependencies beyond `<math.h>`.
* **Zero-Overhead Inlining:** Core vector, quaternion, and $3\times3$ matrix operations are implemented as `static inline` functions.
* **Configurable Precision:** Compile-time switch between 32-bit `float` (default) and 64-bit `double` via `RTM_USE_DOUBLE`.
* **Warning-Clean:** Compiles cleanly under `-Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wdouble-promotion -Wfloat-equal -Werror`.

---

## Mathematical Conventions

All coordinate frames, Euler angles, and attitude kinematics follow **Stevens, Lewis, & Johnson (*Aircraft Control and Simulation*)**, adapted to a **scalar-last** quaternion layout:

### 1. Coordinate Frames & Euler Angles

* **Navigation Frame ($n$):** Local North-East-Down (**NED**).
* **Body Frame ($b$):** Forward-Right-Down (**FRD**).
* **Euler Angles ($\phi, \theta, \psi$):** Aerospace **ZYX** (3-2-1) intrinsic rotation sequence: Yaw ($\psi$) $\rightarrow$ Pitch ($\theta$) $\rightarrow$ Roll ($\phi$).
* **Body Angular Rates ($\boldsymbol{\omega}_{b/n}^b$):** Roll, pitch, and yaw rates $[p, q, r]^T$ in $\text{rad/s}$.

### 2. Quaternion Definition (Scalar-Last)

Unit quaternions represent a rotation by angle $\mu$ about unit axis $\mathbf{e} = [e_x, e_y, e_z]^T$ and are stored in **scalar-last** order $\mathbf{q} = [\mathbf{q}_{1:3}^T, w]^T = [q_1, q_2, q_3, q_0]^T$:

$$\mathbf{q} = \begin{bmatrix} \mathbf{e} \sin(\mu / 2) \\ \cos(\mu / 2) \end{bmatrix} = \begin{bmatrix} q_1 \\ q_2 \\ q_3 \\ q_4 \end{bmatrix}, \quad \|\mathbf{q}\| = \sqrt{{q_1}^2 + {q_2}^2 + {q_3}^2 + {q_0}^2} = 1$$

### 3. Quaternion Multiplication (Hamilton)

Multiplication follows the right-handed **Hamilton convention** ($\mathbf{i}^2 = \mathbf{j}^2 = \mathbf{k}^2 = \mathbf{i}\mathbf{j}\mathbf{k} = -1$) with scalar-last storage $\mathbf{q} = [q_1, q_2, q_3, q_0]^T = [\mathbf{e}^T, q_0]^T$:

$$\mathbf{p} \otimes \mathbf{q} = \begin{bmatrix} p_0 \mathbf{e}_q + q_0 \mathbf{e}_p + \mathbf{e}_p \times \mathbf{e}_q \\ p_0 q_0 - \mathbf{e}_p \cdot \mathbf{e}_q \end{bmatrix}$$

### 4. Rotation Sense (Passive Frame Transformation)

Quaternions and Direction Cosine Matrices ($\mathbf{C}_{b/n}$) represent **passive coordinate transformations** mapping vectors from the navigation frame ($n$) to the body frame ($b$):

$$\mathbf{v}^b = \mathbf{C}_{b/n}(\mathbf{q})\,\mathbf{v}^n \quad \Longleftrightarrow \quad \begin{bmatrix} \mathbf{v}^b \\ 0 \end{bmatrix} = \mathbf{q}^* \otimes \begin{bmatrix} \mathbf{v}^n \\ 0 \end{bmatrix} \otimes \mathbf{q}$$

where $\mathbf{q}^* = [-q_1, -q_2, -q_3, q_0]^T$ is the quaternion conjugate, and:

$$\mathbf{C}_{b/n}(\mathbf{q}) = \begin{bmatrix} q_0^2 + q_1^2 - q_2^2 - q_3^2 & 2(q_1 q_2 + q_0 q_3) & 2(q_1 q_3 - q_0 q_2) \\ 2(q_1 q_2 - q_0 q_3) & q_0^2 - q_1^2 + q_2^2 - q_3^2 & 2(q_2 q_3 + q_0 q_1) \\ 2(q_1 q_3 + q_0 q_2) & 2(q_2 q_3 - q_0 q_1) & q_0^2 - q_1^2 - q_2^2 + q_3^2 \end{bmatrix}$$

### 5. Attitude Kinematics

With body angular rates $\boldsymbol{\omega}_{b/n}^b = [p, q, r]^T$, the quaternion differential equation is:

$$\dot{\mathbf{q}} = \frac{1}{2}\,\mathbf{q} \otimes \begin{bmatrix} \boldsymbol{\omega}_{b/n}^b \\ 0 \end{bmatrix}$$

---

## CMake Integration

Add `detmath` to your project and link the `INTERFACE` target:

```cmake
add_subdirectory(<path-to-detmath>)
target_link_libraries(<your-target> PRIVATE detmath)
```

To use 64-bit `double` precision instead of 32-bit `float`:

```cmake
target_compile_definitions(<your-target> PRIVATE DTM_USE_DOUBLE)
```

---

## Building & Running Unit Tests

```bash
cmake -B build -G Ninja -DCMAKE_C_COMPILER=clang
cmake --build build
ctest --test-dir build --output-on-failure
```

## License

BSD 3-Clause License — see [LICENSE](LICENSE).
