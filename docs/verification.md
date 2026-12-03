# Verification criteria

This file states what "done" means. Tolerances marked *proposed* are frozen in
the test that enforces them before the milestone is claimed.

## Reference policy

1. Exact or manufactured solution first.
2. Published benchmark second, cited next to the expected values in the test.
3. Another code may be used only as an independent checker.
4. Every reported number must be reproducible by `scripts/verify.sh` or a named
   test.

## Scaffold baseline

| Item | Evidence |
| --- | --- |
| CMake configure and build offline with vendored Eigen/doctest | `scripts/verify.sh` |
| doctest suite green | `ctest --test-dir build --output-on-failure` |
| 1D Euler uniform state, Rusanov flux, periodic conservation | `tests/test_euler.cpp` |

## Acceptance criteria

| ID | Case | Reference | Tolerance | Milestone |
| --- | --- | --- | --- | --- |
| V1 | Exact Riemann solver | Analytic 1D Euler solution | fixed in unit tests | M2 |
| V2 | Sod shock tube | Exact Riemann solution | L1/L2 error below fixed bound | M2 |
| V3 | Smooth convergence | Manufactured or analytic smooth case | observed order within fixed band | M3 |
| V4 | Conservation | Integrated mass, momentum, energy | relative drift below fixed bound | M1, M4 |
| V5 | Positivity | Density and pressure after update | strictly positive under documented CFL | M1, M4 |
| V6 | 2D/AMR benchmark | Cited reference or grid-convergence study | fixed in test | M5, M6 |
| V7 | Large 3D case | Measured on target desktop | about 2M cells, time, RSS, deterministic hash | M8 |

## What does not count

- A screenshot of a shock without the CSV that produced it.
- A convergence rate without refinement levels and observed values.
- A 2D/3D result without a conservation diagnostic.
- A large-case claim without measured time, memory, and result hash.
- A benchmark number produced on hardware other than the stated target.

## Reproduce

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

or:

```bash
sh scripts/verify.sh
```
