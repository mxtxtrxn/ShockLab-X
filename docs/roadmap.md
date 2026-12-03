# Roadmap

This roadmap defines the intended scope of ShockLab-X. It is a plan, not a
status report. A milestone is complete only when its exit criteria in
[`verification.md`](verification.md) pass and the whole suite is green.

## Ground rules

1. A feature lands with a test in the same change.
2. No number is reported before `scripts/verify.sh` or a named test produces it.
3. The baseline suite stays green at every milestone.
4. Tolerances and numeric parameters live in tests, not only in prose.
5. A failed target is reported with the measured value and the reason; it is
   not hidden by tuning.

## Cycle 1: verified 1D Euler core

### M0 - Scaffold (done)

Repository structure, vendored Eigen/doctest, CMake build, 1D Euler state,
Rusanov flux, periodic update, smoke tests, and verification script skeleton.

Exit criterion: clean configure, build, and `ctest` pass.

### M1 - 1D Euler and conservative update

Deliverables:
- Conservative variables and primitive conversion with positivity checks.
- Physical flux and Rusanov numerical flux.
- Periodic update with a documented CFL condition.
- Uniform-state and conservation tests.

Exit criteria: V4, V5 (basic).

### M2 - Exact Riemann reference

Deliverables:
- Exact Riemann solver for the 1D Euler equations, with its own unit tests.
- Sod shock tube comparison against the exact solution.
- L1 and L2 error reporting with fixed refinement levels.

Exit criteria: V1, V2.

### M3 - Second-order reconstruction

Deliverables:
- MUSCL reconstruction with a documented limiter.
- Predictor-corrector or equivalent second-order time update.
- Smooth manufactured or analytic case for observed spatial order.

Exit criteria: V3.

### M4 - Conservation and positivity at the cycle boundary

Deliverables:
- Conservation diagnostics for mass, momentum, and energy.
- Positivity-preserving fallback or documented limiter behavior.
- End-to-end verification report.

Exit criteria: V4, V5 and a green full suite.

## Cycle 2: 2D and AMR

### M5 - 2D Euler

Deliverables:
- 2D structured finite-volume update.
- 2D Riemann or shock benchmark with a cited reference.
- Measured runtime and memory for a documented case.

Exit criteria: V6 (2D).

### M6 - Adaptive mesh refinement

Deliverables:
- Block-based or tree-based AMR with a documented refinement criterion.
- Conservative prolongation and restriction.
- Comparison against a uniform fine grid on a fixed case.

Exit criteria: V6 (AMR).

## Cycle 3: 3D and scale

### M7 - 3D Euler

Deliverables:
- 3D finite-volume update with the same conservative core.
- 3D manufactured or benchmark case.
- Positivity and conservation checks.

### M8 - Large measured case

Deliverables:
- About 2M cells measured on the target desktop.
- Wall time, peak RSS, and result hash reported.
- Final verification report and known limitations.

Exit criteria: V7.

## Risks

| Risk | Mitigation |
| --- | --- |
| Exact Riemann solver is wrong | Unit-test it separately and compare with tabulated states |
| Limiter destroys smooth order | Use a smooth case with fixed refinement levels |
| AMR breaks conservation | Test prolongation/restriction and compare against uniform grid |
| 3D case runs out of memory | Measure early; report the largest measured case honestly |
| Scheme produces negative pressure | Add positivity checks and a documented fallback |
