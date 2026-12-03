#include "shocklab/euler/state.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace shocklab::euler {

Primitive to_primitive(const State& state) {
  if (!std::isfinite(state.density) || state.density <= 0.0) {
    throw std::invalid_argument("density must be positive and finite");
  }
  const Scalar velocity = state.momentum / state.density;
  const Scalar kinetic = 0.5 * state.density * velocity * velocity;
  const Scalar pressure = (gamma - 1.0) * (state.energy - kinetic);
  if (!std::isfinite(pressure) || pressure <= 0.0) {
    throw std::invalid_argument("pressure must be positive and finite");
  }
  return Primitive{state.density, velocity, pressure};
}

State from_primitive(const Primitive& primitive) {
  if (!std::isfinite(primitive.density) || primitive.density <= 0.0) {
    throw std::invalid_argument("density must be positive and finite");
  }
  if (!std::isfinite(primitive.pressure) || primitive.pressure <= 0.0) {
    throw std::invalid_argument("pressure must be positive and finite");
  }
  const Scalar momentum = primitive.density * primitive.velocity;
  const Scalar energy =
      primitive.pressure / (gamma - 1.0) +
      0.5 * primitive.density * primitive.velocity * primitive.velocity;
  return State{primitive.density, momentum, energy};
}

State physical_flux(const State& state) {
  const Primitive primitive = to_primitive(state);
  return State{
      state.momentum,
      state.momentum * primitive.velocity + primitive.pressure,
      primitive.velocity * (state.energy + primitive.pressure)};
}

State rusanov_flux(const State& left, const State& right) {
  const Primitive left_primitive = to_primitive(left);
  const Primitive right_primitive = to_primitive(right);

  const Scalar left_speed =
      std::sqrt(gamma * left_primitive.pressure / left_primitive.density);
  const Scalar right_speed =
      std::sqrt(gamma * right_primitive.pressure / right_primitive.density);

  const Scalar max_speed = std::max(
      std::abs(left_primitive.velocity) + left_speed,
      std::abs(right_primitive.velocity) + right_speed);

  const State left_flux = physical_flux(left);
  const State right_flux = physical_flux(right);

  return State{
      0.5 * (left_flux.density + right_flux.density) -
          0.5 * max_speed * (right.density - left.density),
      0.5 * (left_flux.momentum + right_flux.momentum) -
          0.5 * max_speed * (right.momentum - left.momentum),
      0.5 * (left_flux.energy + right_flux.energy) -
          0.5 * max_speed * (right.energy - left.energy)};
}

std::vector<State> advance_periodic(const std::vector<State>& states, Scalar dx, Scalar dt) {
  if (states.size() < 3) {
    throw std::invalid_argument("periodic update needs at least three cells");
  }
  if (dx <= 0.0 || dt < 0.0) {
    throw std::invalid_argument("dx must be positive and dt non-negative");
  }

  const std::size_t n = states.size();
  std::vector<State> interface(n);
  for (std::size_t i = 0; i < n; ++i) {
    interface[i] = rusanov_flux(states[i], states[(i + 1) % n]);
  }

  std::vector<State> next(n);
  for (std::size_t i = 0; i < n; ++i) {
    const State& left_interface = interface[(i + n - 1) % n];
    const State& right_interface = interface[i];
    next[i] = State{
        states[i].density - dt / dx * (right_interface.density - left_interface.density),
        states[i].momentum - dt / dx * (right_interface.momentum - left_interface.momentum),
        states[i].energy - dt / dx * (right_interface.energy - left_interface.energy)};
  }
  return next;
}

} // namespace shocklab::euler
