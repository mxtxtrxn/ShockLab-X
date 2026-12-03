#pragma once

#include "shocklab/core/types.hpp"

#include <vector>

namespace shocklab::euler {

constexpr Scalar gamma = 1.4;

struct State {
  Scalar density;
  Scalar momentum;
  Scalar energy;
};

struct Primitive {
  Scalar density;
  Scalar velocity;
  Scalar pressure;
};

Primitive to_primitive(const State& state);
State from_primitive(const Primitive& primitive);
State physical_flux(const State& state);
State rusanov_flux(const State& left, const State& right);
std::vector<State> advance_periodic(const std::vector<State>& states, Scalar dx, Scalar dt);

} // namespace shocklab::euler
