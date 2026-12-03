# ShockLab-X

A C++17 finite-volume workbench for the compressible Euler equations, built
around conservative shock capturing and exact Riemann benchmarks.

**Repository:** https://github.com/mxtxtrxn/ShockLab-X

The project targets 1D, 2D, and later 3D shock-dominated flows with adaptive
mesh refinement. The scaffold contains a 1D Euler state, a Rusanov flux, a
periodic update, and smoke tests; the larger milestones are planned, not
claimed as complete.

## Problem

A compressible flow solver can produce a convincing shock profile while
violating conservation, creating negative pressures, or smearing a contact
discontinuity. The difficult part is not drawing a shock; it is proving that
the scheme is conservative, positive, and convergent against an exact
reference.

## Hard problem

**Capture shocks and contact discontinuities in a conservative Euler solver,
eventually in 3D with adaptive mesh refinement, while preserving conservation
and positivity and matching exact Riemann and manufactured solutions within
fixed tolerances.**

## Status

| Part | State |
| --- | --- |
| Repository scaffold, offline build, vendored Eigen/doctest, 1D Euler smoke tests | In place |
| Exact Riemann solver, MUSCL reconstruction, verified Sod benchmark | Planned, not implemented |
| 2D/3D Euler, AMR, measured large case | Planned, not implemented |

Nothing in this repository claims that the planned milestones are already done.

## Build and run

The build is offline. Eigen 3.4.0 and doctest 2.4.11 are vendored under
`external/`.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

Without Ninja, omit `-G Ninja` and use the default generator.

The full local verification pipeline is:

```bash
sh scripts/verify.sh
```

## Repository layout

```text
include/shocklab/      Public headers, by layer
  core/                Types and Eigen aliases
  euler/               Euler state, fluxes, updates
src/                   Implementations, same layout as include/
tests/                 doctest suite
apps/                  Small executables
docs/                  Roadmap, verification criteria, methods
scripts/               Verification pipeline
external/doctest/      Vendored doctest 2.4.11 (MIT)
external/eigen/        Vendored Eigen 3.4.0 (MPL-2.0)
data/                  Synthetic inputs only
results/               Generated outputs (not committed)
```

## Roadmap

| Cycle | Milestone | Deliverable |
| --- | --- | --- |
| 0 | M0 | Scaffold, offline build, vendored dependencies, 1D Euler smoke tests |
| 1 | M1 | 1D Euler, conservative flux, CFL, Sod qualitative case |
| 1 | M2 | Exact Riemann solver and Sod error against exact |
| 1 | M3 | MUSCL reconstruction, limiter, smooth convergence study |
| 1 | M4 | Conservation, positivity, and verification report |
| 2 | M5 | 2D Euler with adaptive mesh refinement |
| 2 | M6 | 2D shock benchmarks and measured scaling |
| 3 | M7 | 3D Euler and large measured case |
| 3 | M8 | Robustness, documentation, close-out |

Details and exit criteria are in [`docs/roadmap.md`](docs/roadmap.md) and
[`docs/verification.md`](docs/verification.md).

## Verification policy

1. Exact or manufactured solution first.
2. A published benchmark second, cited next to the test.
3. Another code may be used only as an independent checker.
4. Every reported number must be reproducible by a named test or
   `scripts/verify.sh`.

## Scope and limits

- Target: offline Linux desktop, C++17, CMake, GCC or clang, 4 cores, 16 GB.
- No GPU, Docker, network, database, or system package manager required.
- Data is synthetic or analytic only. No real personal, medical, or financial
  data is used.
- No machine learning component; this is a numerical verification project.
- The committed large-case target is about 2M cells in 3D, measured and
  reported honestly. It is not claimed until the target desktop produces it.
- No turbulence modelling, no multiphysics coupling, and no industrial CFD
  claims.

## License

MIT. See [`LICENSE`](LICENSE). Third-party notices are in
[`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).
