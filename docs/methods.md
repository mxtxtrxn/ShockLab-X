# Methods

This file records the numerical formulation. The scaffold implements the 1D
Euler state, Rusanov flux, and a periodic update; the remaining pieces are the
target formulation for the planned milestones.

## Euler equations

The 1D compressible Euler equations are

```text
dU/dt + dF(U)/dx = 0
U = [rho, rho*u, E]
F(U) = [rho*u, rho*u^2 + p, u*(E + p)]
```

with the ideal-gas closure

```text
p = (gamma - 1) * (E - 0.5 * rho * u^2)
```

and `gamma = 1.4` in the current scaffold.

## Rusanov flux

For left and right states `U_L` and `U_R`:

```text
F_hat = 0.5*(F(U_L) + F(U_R)) - 0.5*a_max*(U_R - U_L)
a_max = max(|u_L| + c_L, |u_R| + c_R)
c = sqrt(gamma * p / rho)
```

The periodic update is

```text
U_i^{n+1} = U_i^n - dt/dx * (F_{i+1/2} - F_{i-1/2})
```

## CFL condition

The planned explicit update uses a documented CFL number and the maximum wave
speed over the mesh. The exact bound is fixed in the test, not only in prose.

## Exact Riemann reference

The planned reference solver computes the exact 1D Riemann solution with the
standard shock/rarefaction/contact structure. It is unit-tested separately
before it is used as an FEM or finite-volume benchmark.

## Second-order reconstruction

The planned MUSCL reconstruction uses a documented limiter. A smooth case with
fixed refinement levels checks the observed order before any shock benchmark is
used to claim accuracy.

## Verification notes

- Conservation is checked by summing the conserved variables before and after a
  periodic update.
- Positivity is checked after every step in the tests.
- No turbulence model, multiphysics coupling, or industrial CFD claim is part
  of this project.
